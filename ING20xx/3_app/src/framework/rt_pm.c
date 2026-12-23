#include "rt_pm.h"
#include "rt_common.h"
#include "ingsoc.h"
#include "platform_api.h"

#define RT_PM_MAX_SLEEP_US 60000000ull

static const rt_pm_board_ops_t *s_board_ops = NULL;
static f_rt_pm_mode_query_cb s_mode_query_cb = NULL;
static f_rt_can_sleep_cb s_active_can_sleep = NULL;
static volatile uint32_t s_pm_locks = 0;
static uint8_t s_sleep_prepared = 0;
static uint8_t s_prepared_mode = PLATFORM_DEEP_SLEEP;
static rt_pm_stats_t s_pm_stats = {0};

static void rt_pm_post_sleep_check(void);

static uint8_t board_ready_for_sleep(void)
{
    if (s_board_ops != NULL && s_board_ops->can_sleep != NULL && !s_board_ops->can_sleep())
    {
        return 0;
    }
    return 1;
}

static uint8_t combined_can_sleep(void)
{
    if (!board_ready_for_sleep())
    {
        return 0;
    }
    if (s_active_can_sleep != NULL && !s_active_can_sleep())
    {
        return 0;
    }
    return 1;
}

void rt_pm_init(const rt_pm_board_ops_t *ops)
{
    s_board_ops = ops;
    s_pm_locks = 0;
    s_sleep_prepared = 0;
    s_prepared_mode = PLATFORM_DEEP_SLEEP;
    rt_noos_set_post_sleep_cb(rt_pm_post_sleep_check);
}

void rt_pm_set_mode_query_cb(f_rt_pm_mode_query_cb cb)
{
    s_mode_query_cb = cb;
}

void rt_pm_lock(uint32_t mask)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    s_pm_locks |= mask;
    __set_PRIMASK(primask);
}

void rt_pm_unlock(uint32_t mask)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    s_pm_locks &= ~mask;
    __set_PRIMASK(primask);
}

uint32_t rt_pm_get_locks(void)
{
    return s_pm_locks;
}

uint8_t rt_pm_can_deep_sleep(void)
{
    return (s_pm_locks == 0u) ? 1u : 0u;
}

const rt_pm_stats_t *rt_pm_get_stats(void)
{
    return &s_pm_stats;
}

_RAM_CODE_ static void pll_lowfreq_wfi_core(void)
{
    const uint32_t reg = AON1_CTRL_BASE + 0x28;
    uint32_t t;

    /* Drop PLL output from 384MHz to ~6.1MHz during WFI. */
    t = io_read(reg);
    t &= ~(0xfffffeul);
    t |= (5u << 1) | (80u << 7) | (63u << 15) | (6u << 21);
    io_write(reg, t);

    __DSB();
    __WFI();
    __ISB();

    /* Restore PLL output to 384MHz. */
    t = io_read(reg);
    t &= ~(0xfffffeul);
    t |= (5u << 1) | (80u << 7) | (1u << 15) | (6u << 21);
    io_write(reg, t);
}

_RAM_CODE_ uint32_t rt_pm_idle_proc(void *dummy, void *user_data)
{
    (void)dummy;
    (void)user_data;
    pll_lowfreq_wfi_core();
    return 0;
}

_RAM_CODE_ void rt_pm_wfi_rf(f_rt_can_sleep_cb can_wfi)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    if (can_wfi != NULL && !can_wfi())
    {
        __set_PRIMASK(primask);
        return;
    }

    pll_lowfreq_wfi_core();
    __set_PRIMASK(primask);
}

_RAM_CODE_ void rt_pm_wfi_usb(f_rt_can_sleep_cb can_wfi)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    if (can_wfi != NULL && !can_wfi())
    {
        __set_PRIMASK(primask);
        return;
    }

    /* Keep PLL at 384MHz for USB 48MHz clock; only divide HCLK/Flash. */
    SYSCTRL_SelectHClk(SYSCTRL_CLK_PLL_DIV_15);
    SYSCTRL_SelectFlashClk(SYSCTRL_CLK_PLL_DIV_15);
    __DSB();
    __WFI();
    __ISB();
    SYSCTRL_SelectFlashClk(SYSCTRL_CLK_PLL_DIV_5);
    SYSCTRL_SelectHClk(SYSCTRL_CLK_PLL_DIV_3);
    __set_PRIMASK(primask);
}

_RAM_CODE_ uint32_t rt_pm_query_deep_sleep_allowed(void *dummy, void *user_data)
{
    (void)dummy;
    (void)user_data;

    if (!rt_pm_can_deep_sleep())
    {
        return 0;
    }
    if (!board_ready_for_sleep())
    {
        return 0;
    }
    if (s_mode_query_cb != NULL)
    {
        return s_mode_query_cb();
    }
    return 0;
}

_RAM_CODE_ uint32_t rt_pm_before_deep_sleep(void *data, void *user_data)
{
    (void)user_data;
    s_prepared_mode = (uint8_t)(uintptr_t)data;
    s_sleep_prepared = 1;
    s_pm_stats.before_cnt++;

    if (s_prepared_mode != PLATFORM_BLE_ONLY_SLEEP)
    {
        if (s_board_ops != NULL && s_board_ops->before_sleep != NULL)
        {
            s_board_ops->before_sleep();
        }
        GIO_EnableRetentionGroupB(1);
        GIO_EnableRetentionGroupA(1);
    }
    return 0;
}

uint32_t rt_pm_on_deep_sleep_wakeup(void *data, void *user_data)
{
    const platform_wakeup_call_info_t *info = (const platform_wakeup_call_info_t *)data;
    (void)user_data;

    if (!s_sleep_prepared)
    {
        s_pm_stats.aborted_unprepared_cnt++;
        return 0;
    }

    s_sleep_prepared = 0;

    if (s_prepared_mode != PLATFORM_BLE_ONLY_SLEEP)
    {
        GIO_EnableRetentionGroupA(0);
        GIO_EnableRetentionGroupB(0);

        if (info->reason == PLATFORM_WAKEUP_REASON_NORMAL)
        {
            s_pm_stats.wakeup_normal_cnt++;
            s_pm_stats.last_wakeup_mode = info->mode;
        }
        else
        {
            s_pm_stats.wakeup_aborted_cnt++;
        }

        if (s_board_ops != NULL && s_board_ops->after_wakeup != NULL)
        {
            s_board_ops->after_wakeup(info->reason);
        }
    }
    else
    {
        s_pm_stats.ble_only_wakeup_cnt++;
    }
    return 0;
}

static void rt_pm_post_sleep_check(void)
{
    if (s_sleep_prepared)
    {
        s_sleep_prepared = 0;
        if (s_prepared_mode != PLATFORM_BLE_ONLY_SLEEP)
        {
            GIO_EnableRetentionGroupA(0);
            GIO_EnableRetentionGroupB(0);
            if (s_board_ops != NULL && s_board_ops->after_wakeup != NULL)
            {
                s_board_ops->after_wakeup(PLATFORM_WAKEUP_REASON_ABORTED);
            }
        }
    }
}

void rt_pm_try_sleep(uint32_t max_cycles, uint8_t has_armed_wakeup_irq, f_rt_can_sleep_cb can_sleep)
{
    if (rt_pm_can_deep_sleep())
    {
        /* Do not enter platform_pre_sleep_processing() while board peripherals (e.g. UART TX)
         * are still draining; otherwise sysPreSleepProcessing() falls back to sys_wfi_proc()
         * with the sleep SysTick already armed for the full period (~500ms at WFI current).
         */
        if (!board_ready_for_sleep())
        {
            return;
        }
        s_active_can_sleep = can_sleep;
        int r = rt_noos_enter_platform_sleep(max_cycles, combined_can_sleep);
        s_active_can_sleep = NULL;
        if (r == 1)
        {
            if (has_armed_wakeup_irq)
            {
                rt_pm_wfi_rf(can_sleep);
            }
            else
            {
                s_pm_stats.short_window_skip_cnt++;
            }
        }
        return;
    }

    if ((s_pm_locks & (RT_PM_LOCK_RADIO_TX | RT_PM_LOCK_RADIO_RX | RT_PM_LOCK_RADIO_RESTORE | RT_PM_LOCK_MODE_SWITCH)) == 0u)
    {
        if (has_armed_wakeup_irq)
        {
            rt_pm_wfi_rf(can_sleep);
        }
    }
}

uint8_t rt_pm_24g_idle(uint8_t deep_sleep_en,
                       uint64_t next_deadline_us,
                       uint8_t timer_armed,
                       f_rt_can_sleep_cb can_sleep)
{
    uint32_t max_cycles;

    if (!deep_sleep_en)
    {
        rt_pm_wfi_rf(can_sleep);
        return 0;
    }

    if (rt_noos_has_pending_host_msg())
    {
        return 1;
    }
    rt_noos_platform_maintenance();
    if (rt_noos_has_pending_host_msg())
    {
        return 1;
    }
    if (can_sleep != NULL && !can_sleep())
    {
        return 0;
    }

    if (!timer_armed)
    {
        max_cycles = (uint32_t)((RT_PM_MAX_SLEEP_US * 32768ull) / 1000000ull);
    }
    else
    {
        uint64_t now = platform_get_us_time();
        uint64_t remain_us;
        if (now >= next_deadline_us)
        {
            return 0;
        }
        remain_us = next_deadline_us - now;
        if (remain_us > RT_PM_MAX_SLEEP_US)
        {
            remain_us = RT_PM_MAX_SLEEP_US;
        }
        max_cycles = (uint32_t)((remain_us * 32768ull) / 1000000ull);
    }

    rt_pm_try_sleep(max_cycles, timer_armed, can_sleep);
    return 0;
}

void rt_pm_ble_idle(void)
{
    if (!board_ready_for_sleep())
    {
        return;
    }
    rt_noos_enter_platform_sleep((uint32_t)-1, board_ready_for_sleep);
}
