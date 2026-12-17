#include "app_pm.h"
#include "ingsoc.h"
#include "platform_api.h"
#include "profile.h"
#include "app_main.h"
#include "app_mode.h"
#include "app_esb.h"

extern void setup_peripherals(void);

static volatile uint32_t pm_locks = 0;
static uint8_t sleep_prepared = 0;
static uint8_t prepared_mode = PLATFORM_DEEP_SLEEP;
static app_pm_stats_t pm_stats = {0};

void app_pm_init(void)
{
    pm_locks = 0;
    sleep_prepared = 0;
    prepared_mode = PLATFORM_DEEP_SLEEP;
    noos_set_post_sleep_cb(app_pm_post_sleep_check);
}

void app_pm_lock(uint32_t mask)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    pm_locks |= mask;
    __set_PRIMASK(primask);
}

void app_pm_unlock(uint32_t mask)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    pm_locks &= ~mask;
    __set_PRIMASK(primask);
}

uint32_t app_pm_get_locks(void)
{
    return pm_locks;
}

uint8_t app_pm_can_deep_sleep(void)
{
    return (pm_locks == 0u) ? 1u : 0u;
}

const app_pm_stats_t *app_pm_get_stats(void)
{
    return &pm_stats;
}

_RAM_CODE_ uint32_t app_pm_query_deep_sleep_allowed(void *dummy, void *user_data)
{
    app_mode_e mode;
    (void)dummy;
    (void)user_data;

    if (!app_pm_can_deep_sleep())
    {
        return 0;
    }

    if (apUART_Check_TXFIFO_EMPTY(APB_UART0) == 0 || apUART_Check_BUSY(APB_UART0) != 0)
    {
        return 0;
    }

    mode = app_mode_get();
    if (mode == APP_MODE_24G)
    {
        if (app_24g_is_idle() == 0)
        {
            return 0;
        }
        return PLATFORM_ALLOW_DEEP_SLEEP;
    }

    if (mode == APP_MODE_BLE)
    {
        return PLATFORM_ALLOW_DEEP_SLEEP | PLATFORM_ALLOW_BLE_ONLY_SLEEP;
    }

    return 0;
}

_RAM_CODE_ uint32_t app_pm_before_deep_sleep(void *data, void *user_data)
{
    (void)user_data;
    prepared_mode = (uint8_t)(uintptr_t)data;
    sleep_prepared = 1;
    pm_stats.before_cnt++;

    if (prepared_mode != PLATFORM_BLE_ONLY_SLEEP)
    {
        app_sys_sleep_prepare();
        GIO_EnableRetentionGroupB(1);
        GIO_EnableRetentionGroupA(1);
    }

    return 0;
}

uint32_t app_pm_on_deep_sleep_wakeup(void *data, void *user_data)
{
    const platform_wakeup_call_info_t *info = (const platform_wakeup_call_info_t *)data;
    (void)user_data;

    if (!sleep_prepared)
    {
        pm_stats.aborted_unprepared_cnt++;
        return 0;
    }

    sleep_prepared = 0;

    if (prepared_mode != PLATFORM_BLE_ONLY_SLEEP)
    {
        GIO_EnableRetentionGroupA(0);
        GIO_EnableRetentionGroupB(0);

        if (info->reason == PLATFORM_WAKEUP_REASON_NORMAL)
        {
            pm_stats.wakeup_normal_cnt++;
            pm_stats.last_wakeup_mode = info->mode;
            setup_peripherals();
        }
        else
        {
            pm_stats.wakeup_aborted_cnt++;
            app_hardware_init();
        }
    }
    else
    {
        pm_stats.ble_only_wakeup_cnt++;
    }

    app_sys_wakeup_callback(info->reason);
    return 0;
}

void app_pm_post_sleep_check(void)
{
    if (sleep_prepared)
    {
        sleep_prepared = 0;
        if (prepared_mode != PLATFORM_BLE_ONLY_SLEEP)
        {
            GIO_EnableRetentionGroupA(0);
            GIO_EnableRetentionGroupB(0);
            app_hardware_init();
        }
    }
}

_RAM_CODE_ void app_pm_lowfreq_wfi(f_noos_can_sleep_cb can_wfi)
{
    const uint32_t reg = AON1_CTRL_BASE + 0x28;
    uint32_t primask = __get_PRIMASK();
    uint32_t t;

    __disable_irq();
    if (can_wfi != NULL && !can_wfi())
    {
        __set_PRIMASK(primask);
        return;
    }

    t = io_read(reg);
    t &= ~(0xfffffeul);
    t |= (5u << 1) | (80u << 7) | (63u << 15) | (6u << 21);
    io_write(reg, t);

    __DSB();
    __WFI();
    __ISB();

    t = io_read(reg);
    t &= ~(0xfffffeul);
    t |= (5u << 1) | (80u << 7) | (1u << 15) | (6u << 21);
    io_write(reg, t);

    __set_PRIMASK(primask);
}

void app_pm_try_sleep(uint32_t max_cycles, uint8_t has_armed_wakeup_irq, f_noos_can_sleep_cb can_sleep)
{
    if (app_pm_can_deep_sleep())
    {
        int r = noos_enter_platform_sleep(max_cycles, can_sleep);
        if (r == 1)
        {
            if (has_armed_wakeup_irq)
            {
                app_pm_lowfreq_wfi(can_sleep);
            }
            else
            {
                pm_stats.short_window_skip_cnt++;
            }
        }
        return;
    }

    if ((pm_locks & (PM_LOCK_RADIO_TX | PM_LOCK_RADIO_RX | PM_LOCK_RADIO_RESTORE | PM_LOCK_MODE_SWITCH)) == 0u)
    {
        if (has_armed_wakeup_irq)
        {
            app_pm_lowfreq_wfi(can_sleep);
        }
    }
}
