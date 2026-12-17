#include "app_mode.h"
#include "app_esb.h"
#include "app_main.h"
#include "app_pm.h"
#include "noos_impl.h"
#include "bsp_usb_hid_iap.h"
#include "platform_api.h"
#include "uart_console.h"

#define USB_SUSPEND_WFI_DELAY_US 2000000u
#define LP_PERIOD_US             500000u
#define LP_PERIOD_SLOTS          (LP_PERIOD_US / 625u)
#define LP_MAX_SLEEP_US          60000000ull
#define LP_SHORT_TEST_US         2000u

/* Stage 1A control baseline: skip ESB init/TX, verify pure Platform in-place deep sleep. */
#ifndef APP_STAGE1A_NO_RF
#define APP_STAGE1A_NO_RF        1
#endif

static app_mode_e current_mode = APP_MODE_INVALID;
static volatile app_mode_e pending_mode = APP_MODE_INVALID;
static volatile uint8_t usb_suspended = 0;
static volatile uint64_t usb_suspend_since_us = 0;

static uint8_t is_lowpower = 0;
static volatile uint8_t lp_timer_armed = 0;
static volatile uint8_t deepsleep_to_send_flag = 0;
static uint64_t next_lp_deadline_us = 0;
static uint64_t last_lp_tick_us = 0;
static uint32_t lp_tick_cnt = 0;
static uint32_t last_lp_delta_us = 0;

static void app_usb_run(void);
static void app_24g_run(void);

static void app_mode_usb_event(uint8_t event)
{
    switch (event)
    {
    case USB_EVT_SUSPEND:
        if (!usb_suspended)
        {
            usb_suspend_since_us = platform_get_us_time();
            usb_suspended = 1;
        }
        break;
    case USB_EVT_RESUME:
    case USB_EVT_RESET:
    case USB_EVT_SET_ADDRESS:
    case USB_EVT_ENABLED:
    case USB_EVT_DISABLED:
        usb_suspended = 0;
        break;
    default:
        break;
    }
}

static uint64_t read_usb_suspend_since_us(void)
{
    uint32_t primask = __get_PRIMASK();
    uint64_t ts;
    __disable_irq();
    ts = usb_suspend_since_us;
    __set_PRIMASK(primask);
    return ts;
}

_RAM_CODE_ static void usb_suspend_wfi(void)
{
    uint32_t primask;

    if (!usb_suspended)
    {
        return;
    }

    if (platform_get_us_time() - read_usb_suspend_since_us() < USB_SUSPEND_WFI_DELAY_US)
    {
        return;
    }

    primask = __get_PRIMASK();
    __disable_irq();
    if (!usb_suspended || app_mode_switch_pending() || uart_console_has_pending())
    {
        __set_PRIMASK(primask);
        return;
    }

    SYSCTRL_SelectHClk(SYSCTRL_CLK_PLL_DIV_15);
    SYSCTRL_SelectFlashClk(SYSCTRL_CLK_PLL_DIV_15);
    __DSB();
    __WFI();
    __ISB();
    SYSCTRL_SelectFlashClk(SYSCTRL_CLK_PLL_DIV_5);
    SYSCTRL_SelectHClk(SYSCTRL_CLK_PLL_DIV_3);
    __set_PRIMASK(primask);
}

static void radio_deepsleep_send(void)
{
    if (!is_lowpower)
    {
        lp_timer_armed = 0;
        return;
    }
    deepsleep_to_send_flag = 1;
    next_lp_deadline_us = platform_get_us_time() + LP_PERIOD_US;
    platform_set_timer(radio_deepsleep_send, LP_PERIOD_SLOTS);
}

void app_lowpower_enable(void)
{
    uint64_t now;
    if (current_mode != APP_MODE_24G || is_lowpower)
    {
        return;
    }
    now = platform_get_us_time();
    platform_printf("enable lowpower (no_rf=%d)\r\n", APP_STAGE1A_NO_RF);
    is_lowpower = 1;
    lp_timer_armed = 1;
    deepsleep_to_send_flag = 0;
    last_lp_tick_us = now;
    next_lp_deadline_us = now + LP_PERIOD_US;
    platform_set_timer(radio_deepsleep_send, LP_PERIOD_SLOTS);
    app_pm_unlock(PM_LOCK_USER_ACTIVE);
}

void app_lowpower_disable(void)
{
    if (lp_timer_armed)
    {
        platform_set_timer(radio_deepsleep_send, 0);
        lp_timer_armed = 0;
    }
    is_lowpower = 0;
    deepsleep_to_send_flag = 0;
    app_pm_lock(PM_LOCK_USER_ACTIVE);
}

uint8_t app_is_lowpower(void)
{
    return is_lowpower;
}

app_mode_e app_mode_get(void)
{
    return current_mode;
}

void app_mode_request_switch(app_mode_e mode)
{
    if (mode == APP_MODE_INVALID || mode == current_mode)
    {
        return;
    }
    pending_mode = mode;
}

uint8_t app_mode_switch_pending(void)
{
    return (pending_mode != APP_MODE_INVALID && pending_mode != current_mode) ? 1u : 0u;
}

static void app_mode_apply_switch(app_mode_e target)
{
    app_pm_lock(PM_LOCK_MODE_SWITCH);

    if (current_mode == APP_MODE_USB)
    {
        bsp_usb_disable();
        usb_suspended = 0;
        app_pm_unlock(PM_LOCK_USB);
    }
    else if (current_mode == APP_MODE_24G)
    {
        app_lowpower_disable();
        app_esb_stop();
    }

    current_mode = target;
    pending_mode = APP_MODE_INVALID;

    if (current_mode == APP_MODE_24G)
    {
        app_pm_lock(PM_LOCK_USER_ACTIVE);
#if !APP_STAGE1A_NO_RF
        platform_printf("2.4G start : %d\r\n", app_esb_start());
#endif
        noos_set_bare_entry(app_24g_run);
    }
    else if (current_mode == APP_MODE_USB)
    {
        usb_suspended = 0;
        app_pm_lock(PM_LOCK_USB);
        bsp_usb_init();
        noos_set_bare_entry(app_usb_run);
    }
    else if (current_mode == APP_MODE_BLE)
    {
        app_pm_unlock(PM_LOCK_USER_ACTIVE);
        noos_set_bare_entry(NULL);
    }

    app_pm_unlock(PM_LOCK_MODE_SWITCH);
    platform_printf("mode: %s\r\n",
                    current_mode == APP_MODE_USB ? "USB" :
                    current_mode == APP_MODE_24G ? "2.4G" : "BLE");
}

static uint8_t can_24g_sleep(void)
{
    if (app_mode_switch_pending() || uart_console_has_pending())
    {
        return 0;
    }
    if (deepsleep_to_send_flag || app_esb_has_pending_evt() || !app_24g_is_idle())
    {
        return 0;
    }
    return 1;
}

static uint32_t calc_24g_sleep_cycles(uint8_t *expired)
{
    uint64_t now;
    uint64_t remain_us;

    if (!lp_timer_armed)
    {
        *expired = 0;
        return (uint32_t)((LP_MAX_SLEEP_US * 32768ull) / 1000000ull);
    }

    now = platform_get_us_time();
    if (now >= next_lp_deadline_us)
    {
        *expired = 1;
        return 0;
    }

    *expired = 0;
    remain_us = next_lp_deadline_us - now;
    if (remain_us > LP_MAX_SLEEP_US)
    {
        remain_us = LP_MAX_SLEEP_US;
    }
    return (uint32_t)((remain_us * 32768ull) / 1000000ull);
}

static void app_usb_run(void)
{
    while (current_mode == APP_MODE_USB)
    {
        loop_uart_console();
        app_main_loop();

        if (app_mode_switch_pending())
        {
            app_mode_apply_switch(pending_mode);
            break;
        }

        usb_suspend_wfi();
    }
}

static void app_24g_run(void)
{
    while (current_mode == APP_MODE_24G)
    {
        loop_uart_console();
        app_esb_poll();

        /* Step 1: prioritize mode switch before scheduling new TX or sleep. */
        if (app_mode_switch_pending())
        {
            if (app_24g_is_idle())
            {
                app_mode_apply_switch(pending_mode);
                break;
            }
            continue;
        }

        /* Step 2: real-time 2.4G work (Stage 1A no-RF: plain RAM counter only). */
        if (deepsleep_to_send_flag)
        {
            uint64_t now = platform_get_us_time();
            deepsleep_to_send_flag = 0;
            last_lp_delta_us = (uint32_t)(now - last_lp_tick_us);
            last_lp_tick_us = now;
            lp_tick_cnt++;
#if !APP_STAGE1A_NO_RF
            ingesb_work_state_t state;
            ingesb_get_state(&state);
            if (state == INGESB_STATE_IDLE)
            {
                ingesb_lle_init_patch();
                app_esb_send_test();
            }
#endif
        }

        if (!app_24g_is_idle() || app_esb_has_pending_evt() || uart_console_has_pending())
        {
            continue;
        }

        /* Step 3: idle maintenance window (only when lowpower/timer active). */
        if (is_lowpower)
        {
            uint8_t expired = 0;
            uint32_t max_cycles;

            if (noos_has_pending_host_msg())
            {
                break;
            }
            noos_platform_maintenance();
            if (noos_has_pending_host_msg())
            {
                break;
            }
            if (app_mode_switch_pending() || deepsleep_to_send_flag || uart_console_has_pending())
            {
                continue;
            }

            max_cycles = calc_24g_sleep_cycles(&expired);
            if (!expired)
            {
                app_pm_try_sleep(max_cycles, lp_timer_armed, can_24g_sleep);
            }
        }
        else
        {
            /* Active 2.4G bare mode: wait for UART/GPIO/RF IRQ at low PLL. */
            app_pm_lowfreq_wfi(can_24g_sleep);
        }
    }
}

void app_mode_print_stats(void)
{
    const app_pm_stats_t *s = app_pm_get_stats();
    platform_printf("stat: tick=%lu delta=%luus before=%lu normal=%lu abort=%lu unprep=%lu short_skip=%lu mode=%u locks=0x%lx\r\n",
                    (unsigned long)lp_tick_cnt,
                    (unsigned long)last_lp_delta_us,
                    (unsigned long)s->before_cnt,
                    (unsigned long)s->wakeup_normal_cnt,
                    (unsigned long)s->wakeup_aborted_cnt,
                    (unsigned long)s->aborted_unprepared_cnt,
                    (unsigned long)s->short_window_skip_cnt,
                    (unsigned)s->last_wakeup_mode,
                    (unsigned long)app_pm_get_locks());
}

/* Stage 1A check: short deadline (<100 cycles) with no MSS timer must not hang in WFI. */
void app_mode_test_short_window(void)
{
    uint64_t start;
    uint64_t deadline;
    uint32_t loops = 0;

    if (current_mode != APP_MODE_24G)
    {
        return;
    }

    app_lowpower_disable();
    app_pm_unlock(PM_LOCK_USER_ACTIVE);

    start = platform_get_us_time();
    deadline = start + LP_SHORT_TEST_US;
    while (platform_get_us_time() < deadline)
    {
        uint64_t now = platform_get_us_time();
        if (now >= deadline)
        {
            break;
        }
        uint32_t cycles = (uint32_t)(((deadline - now) * 32768ull) / 1000000ull);
        app_pm_try_sleep(cycles, 0u, can_24g_sleep);
        loops++;
    }

    app_pm_lock(PM_LOCK_USER_ACTIVE);
    platform_printf("short ok: elapsed=%luus loops=%lu short_skip=%lu\r\n",
                    (unsigned long)(platform_get_us_time() - start),
                    (unsigned long)loops,
                    (unsigned long)app_pm_get_stats()->short_window_skip_cnt);
}

static void app_ble_idle(void)
{
    if (app_main_loop() == 0)
    {
        noos_enter_platform_sleep((uint32_t)-1, NULL);
    }
}

void app_mode_init(void)
{
    bsp_usb_evt_handler_register(app_mode_usb_event);
    noos_set_ble_idle_cb(app_ble_idle);
    app_mode_apply_switch(APP_MODE_24G);
}
