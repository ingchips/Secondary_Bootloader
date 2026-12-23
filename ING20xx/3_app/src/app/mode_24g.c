#include "mode_24g.h"
#include "rt_mode.h"
#include "rt_pm.h"
#include "esb_radio.h"
#include "app_main.h"
#include "uart_console.h"
#include "platform_api.h"

#define LP_PERIOD_US        500000u
#define LP_PERIOD_SLOTS     (LP_PERIOD_US / 625u)
#define LP_SHORT_TEST_US    2000u
#define LP_DEFER_WFI_US     6000u

/* Stage 1B: set to 0 to run real 2.4G ESB TX + Companion Patch[7] in-place Deep Sleep. */
#ifndef APP_STAGE1A_NO_RF
#define APP_STAGE1A_NO_RF   0
#endif

static uint8_t s_lowpower = 0;
static volatile uint8_t s_timer_armed = 0;
static volatile uint8_t s_tick_flag = 0;
static uint8_t s_tx_deferred = 0;
static uint64_t s_next_deadline_us = 0;
static uint64_t s_last_tick_us = 0;
static uint32_t s_tick_cnt = 0;
static uint32_t s_tx_defer_cnt = 0;
static uint32_t s_last_delta_us = 0;

static void lp_period_timer_cb(void)
{
    if (!s_lowpower)
    {
        s_timer_armed = 0;
        return;
    }
    s_tick_flag = 1;
    s_next_deadline_us = platform_get_us_time() + LP_PERIOD_US;
    platform_set_timer(lp_period_timer_cb, LP_PERIOD_SLOTS);
}

void mode_24g_lowpower_enable(void)
{
    uint64_t now;
    if (rt_mode_current() != RT_MODE_24G || s_lowpower)
    {
        return;
    }

    now = platform_get_us_time();
    platform_printf("enable lowpower (no_rf=%d)\r\n", APP_STAGE1A_NO_RF);
    s_lowpower = 1;
    s_timer_armed = 1;
    s_tick_flag = 0;
    s_last_tick_us = now;
    s_next_deadline_us = now + LP_PERIOD_US;
    platform_set_timer(lp_period_timer_cb, LP_PERIOD_SLOTS);
    rt_pm_unlock(RT_PM_LOCK_USER_ACTIVE);
}

void mode_24g_lowpower_disable(void)
{
    if (s_timer_armed)
    {
        platform_set_timer(lp_period_timer_cb, 0);
        s_timer_armed = 0;
    }
    s_lowpower = 0;
    s_tick_flag = 0;
    s_tx_deferred = 0;
    rt_pm_lock(RT_PM_LOCK_USER_ACTIVE);
}

uint8_t mode_24g_is_lowpower(void)
{
    return s_lowpower;
}

static uint8_t mode_24g_can_sleep(void)
{
    if (rt_mode_switch_pending() || uart_console_has_pending())
    {
        return 0;
    }
    if (s_tick_flag || esb_radio_has_pending_evt() || !esb_radio_is_idle())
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
#if !APP_STAGE1A_NO_RF
        s_tx_deferred = 1;
#endif
    }

#if !APP_STAGE1A_NO_RF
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
#endif
}

static rt_mode_step_t mode_24g_begin_enter(void)
{
    rt_pm_lock(RT_PM_LOCK_USER_ACTIVE);
#if !APP_STAGE1A_NO_RF
    if (esb_radio_start() != INGESB_SUCCESS)
    {
        rt_pm_unlock(RT_PM_LOCK_USER_ACTIVE);
        return RT_MODE_STEP_FAILED;
    }
#endif
    return RT_MODE_STEP_DONE;
}

static rt_mode_step_t mode_24g_begin_exit(void)
{
    mode_24g_lowpower_disable();
    esb_radio_stop();
    rt_pm_unlock(RT_PM_LOCK_USER_ACTIVE);
    return RT_MODE_STEP_DONE;
}

static uint8_t mode_24g_can_switch_out(void)
{
    return esb_radio_is_idle();
}

static uint32_t mode_24g_query_deep_sleep(void)
{
    return (esb_radio_is_idle() && !s_tx_deferred) ? PLATFORM_ALLOW_DEEP_SLEEP : 0u;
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
        if (rt_mode_switch_pending())
        {
            if (rt_mode_process_switch())
            {
                break;
            }
            continue;
        }

        /* 3. Periodic 2.4G work (including retry after 32K calibration deferral) */
        mode_24g_handle_tick();

        /* 4. Framework idle: maintenance + Deep Sleep or low-freq WFI */
        if (!mode_24g_can_sleep())
        {
            continue;
        }
        {
            uint64_t deadline = s_tx_deferred
                ? (platform_get_us_time() + LP_DEFER_WFI_US)
                : s_next_deadline_us;
            if (rt_pm_24g_idle(s_lowpower, deadline, s_timer_armed, mode_24g_can_sleep))
            {
                break; /* Yield once to drain pending Host messages. */
            }
        }
    }
}

void mode_24g_print_stats(void)
{
    const rt_pm_stats_t *s = rt_pm_get_stats();
    platform_printf("stat: tick=%lu defer=%lu delta=%luus before=%lu normal=%lu abort=%lu unprep=%lu short_skip=%lu mode=%u locks=0x%lx\r\n",
                    (unsigned long)s_tick_cnt,
                    (unsigned long)s_tx_defer_cnt,
                    (unsigned long)s_last_delta_us,
                    (unsigned long)s->before_cnt,
                    (unsigned long)s->wakeup_normal_cnt,
                    (unsigned long)s->wakeup_aborted_cnt,
                    (unsigned long)s->aborted_unprepared_cnt,
                    (unsigned long)s->short_window_skip_cnt,
                    (unsigned)s->last_wakeup_mode,
                    (unsigned long)rt_pm_get_locks());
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
    rt_pm_unlock(RT_PM_LOCK_USER_ACTIVE);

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
        cycles = (uint32_t)(((deadline - now) * 32768ull) / 1000000ull);
        rt_pm_try_sleep(cycles, 0u, mode_24g_can_sleep);
        loops++;
    }

    rt_pm_lock(RT_PM_LOCK_USER_ACTIVE);
    platform_printf("short ok: elapsed=%luus loops=%lu short_skip=%lu\r\n",
                    (unsigned long)(platform_get_us_time() - start),
                    (unsigned long)loops,
                    (unsigned long)rt_pm_get_stats()->short_window_skip_cnt);
}

static const rt_mode_ops_t s_mode_24g_ops = {
    .begin_enter      = mode_24g_begin_enter,
    .poll_enter       = NULL,
    .begin_exit       = mode_24g_begin_exit,
    .poll_exit        = NULL,
    .run              = mode_24g_run,
    .can_switch_out   = mode_24g_can_switch_out,
    .query_deep_sleep = mode_24g_query_deep_sleep,
};

void mode_24g_register(void)
{
    rt_mode_register(RT_MODE_24G, &s_mode_24g_ops);
}
