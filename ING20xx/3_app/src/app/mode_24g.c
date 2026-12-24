#include "mode_24g.h"
#include "rt_mode.h"
#include "rt_pm.h"
#include "board.h"
#include "esb_radio.h"
#include "app_main.h"
#include "uart_console.h"
#include "platform_api.h"

#define LP_PERIOD_US            500000u
#define LP_PERIOD_SLOTS         (LP_PERIOD_US / 625u)
#define LP_SHORT_TEST_US        2000u
#define LP_DEFER_WFI_CYCLES     200u    /* ~6.1 ms WFI cap while TX waits for 32K calibration */
#define MODE_24G_EXIT_TIMEOUT_US 200000u /* Wait out ~33 ms 32K calibration before exiting */

static uint8_t s_lowpower = 0;
static volatile uint8_t s_tick_flag = 0;
static uint8_t s_tx_deferred = 0;
static uint64_t s_last_tick_us = 0;
static uint64_t s_exit_start_us = 0;
static uint32_t s_tick_cnt = 0;
static uint32_t s_tx_defer_cnt = 0;
static uint32_t s_last_delta_us = 0;

static void lp_period_timer_cb(void)
{
    if (!s_lowpower)
    {
        return;
    }
    s_tick_flag = 1;
    platform_set_timer(lp_period_timer_cb, LP_PERIOD_SLOTS);
}

void mode_24g_lowpower_enable(void)
{
    if (rt_mode_current() != RT_MODE_24G || s_lowpower)
    {
        return;
    }

    platform_printf("enable lowpower\r\n");
    s_lowpower = 1;
    s_tick_flag = 0;
    s_last_tick_us = platform_get_us_time();
    platform_set_timer(lp_period_timer_cb, LP_PERIOD_SLOTS);
}

void mode_24g_lowpower_disable(void)
{
    if (s_lowpower)
    {
        platform_set_timer(lp_period_timer_cb, 0);
    }
    s_lowpower = 0;
    s_tick_flag = 0;
    s_tx_deferred = 0;
}

/* Pending loop events checked under PRIMASK=1 right before entering sleep/WFI.
 * Active LLE TX/RX does NOT block WFI (independent clock domain); it only inhibits
 * Deep Sleep via `mode_24g_query_deep_sleep()`.
 */
static uint8_t mode_24g_can_idle(void)
{
    if (rt_mode_is_switching() || uart_console_has_pending() ||
        s_tick_flag || esb_radio_has_pending_evt())
    {
        return 0;
    }
    return 1;
}

static void mode_24g_handle_tick(void)
{
    if (s_tick_flag)
    {
        uint64_t now = platform_get_us_time();
        s_tick_flag = 0;
        s_last_delta_us = (uint32_t)(now - s_last_tick_us);
        s_last_tick_us = now;
        s_tick_cnt++;
        s_tx_deferred = 1;
    }

    if (s_tx_deferred && esb_radio_is_idle())
    {
        int ret = esb_radio_send_test();
        if (ret == PLATFORM_LLE_ERR_BUSY)
        {
            s_tx_defer_cnt++;
        }
        else
        {
            s_tx_deferred = 0;
        }
    }
}

static rt_mode_step_t mode_24g_begin_enter(void)
{
    if (esb_radio_start() != INGESB_SUCCESS)
    {
        return RT_MODE_STEP_FAILED;
    }
    return RT_MODE_STEP_DONE;
}

static rt_mode_step_t mode_24g_begin_exit(void)
{
    int ret;

    mode_24g_lowpower_disable();
    s_exit_start_us = platform_get_us_time();
    ret = esb_radio_stop();
    if (ret == PLATFORM_LLE_OK)
    {
        return RT_MODE_STEP_DONE;
    }
    if (ret == PLATFORM_LLE_ERR_BUSY)
    {
        return RT_MODE_STEP_IN_PROGRESS;
    }
    return RT_MODE_STEP_FAILED;
}

static rt_mode_step_t mode_24g_poll_exit(void)
{
    int ret;

    /* Advance Platform maintenance so 32K calibration completion clears FACT_REQ_CALIB. */
    rt_noos_platform_maintenance();
    ret = esb_radio_stop();
    if (ret == PLATFORM_LLE_OK)
    {
        return RT_MODE_STEP_DONE;
    }
    if (ret == PLATFORM_LLE_ERR_BUSY &&
        (platform_get_us_time() - s_exit_start_us) < MODE_24G_EXIT_TIMEOUT_US)
    {
        return RT_MODE_STEP_IN_PROGRESS;
    }
    platform_printf("2.4G exit failed/timeout (ret=%d)\r\n", ret);
    return RT_MODE_STEP_FAILED;
}

static uint8_t mode_24g_can_switch_out(void)
{
    return esb_radio_is_idle();
}

static uint32_t mode_24g_query_deep_sleep(void)
{
    return (s_lowpower && esb_radio_is_idle() && !s_tx_deferred)
        ? PLATFORM_ALLOW_DEEP_SLEEP : 0u;
}

static void mode_24g_run(void)
{
    while (rt_mode_current() == RT_MODE_24G)
    {
        /* 1. Application tasks */
        loop_uart_console();
        app_main_loop();
        esb_radio_poll();

        /* 2. Mode switch takes priority over new TX or sleep */
        if (rt_mode_is_switching())
        {
            if (rt_mode_process_switch())
            {
                break;
            }
            continue;
        }

        /* 3. Periodic 2.4G work (including retry after 32K calibration deferral) */
        mode_24g_handle_tick();

        /* 4. User peripheral readiness check + unified PM entry */
        if (!board_uart_is_idle() || !mode_24g_can_idle())
        {
            continue;
        }
        {
            uint32_t max_cycles = s_tx_deferred ? LP_DEFER_WFI_CYCLES : RT_PM_SLEEP_FOREVER;
            if (rt_pm_24g_idle(s_lowpower, max_cycles, mode_24g_can_idle))
            {
                break; /* Yield once to drain pending Host messages. */
            }
        }
    }
}

void mode_24g_print_stats(void)
{
    const rt_pm_stats_t *s = rt_pm_get_stats();
    platform_printf("stat: tick=%lu defer=%lu delta=%luus before=%lu normal=%lu abort=%lu unprep=%lu skip=%lu mode=%u\r\n",
                    (unsigned long)s_tick_cnt,
                    (unsigned long)s_tx_defer_cnt,
                    (unsigned long)s_last_delta_us,
                    (unsigned long)s->before_cnt,
                    (unsigned long)s->wakeup_normal_cnt,
                    (unsigned long)s->wakeup_aborted_cnt,
                    (unsigned long)s->aborted_unprepared_cnt,
                    (unsigned long)s->sleep_skip_cnt,
                    (unsigned)s->last_wakeup_mode);
}

void mode_24g_test_short_window(void)
{
    uint64_t start;
    uint64_t deadline;
    uint32_t loops = 0;

    if (rt_mode_current() != RT_MODE_24G)
    {
        return;
    }

    mode_24g_lowpower_disable();
    /* Wait until UART TX drains so WFI does not stretch while printing. */
    while (!board_uart_is_idle()) {}

    start = platform_get_us_time();
    deadline = start + LP_SHORT_TEST_US;
    while (platform_get_us_time() < deadline)
    {
        uint64_t now = platform_get_us_time();
        uint32_t cycles;
        if (now >= deadline)
        {
            break;
        }
        cycles = rt_pm_us_to_cycles((uint32_t)(deadline - now));
        (void)rt_noos_enter_platform_sleep(cycles, mode_24g_can_idle);
        loops++;
    }

    platform_printf("short ok: elapsed=%luus loops=%lu skip=%lu\r\n",
                    (unsigned long)(platform_get_us_time() - start),
                    (unsigned long)loops,
                    (unsigned long)rt_pm_get_stats()->sleep_skip_cnt);
}

static const rt_mode_ops_t s_mode_24g_ops = {
    .begin_enter      = mode_24g_begin_enter,
    .poll_enter       = NULL,
    .begin_exit       = mode_24g_begin_exit,
    .poll_exit        = mode_24g_poll_exit,
    .run              = mode_24g_run,
    .can_switch_out   = mode_24g_can_switch_out,
    .query_deep_sleep = mode_24g_query_deep_sleep,
};

void mode_24g_register(void)
{
    rt_mode_register(RT_MODE_24G, &s_mode_24g_ops);
}
