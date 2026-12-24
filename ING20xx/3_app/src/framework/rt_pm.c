#include "rt_pm.h"
#include "rt_common.h"
#include "ingsoc.h"
#include "platform_api.h"

static const rt_pm_board_ops_t *s_board_ops = NULL;
static f_rt_pm_mode_query_cb s_mode_query_cb = NULL;
static f_rt_pm_sleep_allowed_cb s_user_sleep_allowed_cb = NULL;
static uint8_t s_sleep_prepared = 0;
static uint8_t s_prepared_mode = PLATFORM_DEEP_SLEEP;
static rt_pm_stats_t s_pm_stats = {0};

void rt_pm_init(const rt_pm_board_ops_t *ops)
{
    s_board_ops = ops;
    s_sleep_prepared = 0;
    s_prepared_mode = PLATFORM_DEEP_SLEEP;
}

void rt_pm_set_mode_query_cb(f_rt_pm_mode_query_cb cb)
{
    s_mode_query_cb = cb;
}

void rt_pm_set_user_sleep_allowed_cb(f_rt_pm_sleep_allowed_cb cb)
{
    s_user_sleep_allowed_cb = cb;
}

const rt_pm_stats_t *rt_pm_get_stats(void)
{
    return &s_pm_stats;
}

_RAM_CODE_ static void pll_lowfreq_wfi_core(void)
{
    const uint32_t reg = AON1_CTRL_BASE + 0x28;
    uint32_t saved = io_read(reg);
    uint32_t low = (saved & ~(0x3fu << 15)) | (63u << 15);

    /* Divide PLL output by 63 during WFI, preserving board PLL settings on wakeup. */
    io_write(reg, low);

    __DSB();
    __WFI();
    __ISB();

    io_write(reg, saved);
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
    uint32_t aon1_reg5;
    SYSCTRL_ClkMode saved_hclk;
    SYSCTRL_ClkMode saved_flash;

    __disable_irq();
    if (can_wfi != NULL && !can_wfi())
    {
        __set_PRIMASK(primask);
        return;
    }

    aon1_reg5 = io_read(AON1_CTRL_BASE + 0x18);
    saved_hclk  = (aon1_reg5 & (1u << 30)) ? (SYSCTRL_ClkMode)((aon1_reg5 >> 20) & 0x0Fu) : SYSCTRL_CLK_SLOW;
    saved_flash = (aon1_reg5 & (1u << 31)) ? (SYSCTRL_ClkMode)((aon1_reg5 >> 24) & 0x0Fu) : SYSCTRL_CLK_SLOW;

    /* Keep PLL unchanged for USB 48MHz clock; only divide HCLK/Flash during WFI. */
    SYSCTRL_SelectHClk(SYSCTRL_CLK_PLL_DIV_15);
    SYSCTRL_SelectFlashClk(SYSCTRL_CLK_PLL_DIV_15);
    __DSB();
    __WFI();
    __ISB();
    SYSCTRL_SelectFlashClk(saved_flash);
    SYSCTRL_SelectHClk(saved_hclk);
    __set_PRIMASK(primask);
}

_RAM_CODE_ uint32_t rt_pm_query_deep_sleep_allowed(void *dummy, void *user_data)
{
    uint32_t allowed;
    (void)dummy;
    (void)user_data;

    allowed = (s_mode_query_cb != NULL) ? s_mode_query_cb() : 0u;
    if (allowed == 0u)
    {
        return 0u;
    }
    if (s_user_sleep_allowed_cb != NULL && !s_user_sleep_allowed_cb())
    {
        return 0u;
    }
    return allowed;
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

uint8_t rt_pm_24g_idle(uint8_t deep_sleep_en,
                       uint32_t max_cycles,
                       f_rt_can_sleep_cb can_sleep)
{
    if (!deep_sleep_en)
    {
        rt_pm_wfi_rf(can_sleep);
        return 0;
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

    if (rt_noos_enter_platform_sleep(max_cycles, can_sleep) == 1)
    {
        s_pm_stats.sleep_skip_cnt++;
    }
    return 0;
}

void rt_pm_ble_idle(void)
{
    (void)rt_noos_enter_platform_sleep(RT_PM_SLEEP_FOREVER, NULL);
}
