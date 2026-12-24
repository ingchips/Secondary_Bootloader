/**
 * @file    rt_pm.h
 * @brief   Unified Power Management (PM) layer for BLE, 2.4G, and USB modes.
 *
 * Responsibilities:
 * - Unified low-frequency WFI helpers for RF (`rt_pm_wfi_rf`) and USB (`rt_pm_wfi_usb`).
 * - Paired `BEFORE_DEEP_SLEEP` / `ON_DEEP_SLEEP_WAKEUP` state machine ensuring
 *   GPIO retention is always released even when Deep Sleep is aborted.
 * - Clean sleep entry points (`rt_pm_24g_idle`, `rt_pm_ble_idle`) delegating
 *   WFI vs. Deep Sleep selection to the active mode's `query_deep_sleep` callback
 *   and ROM `sysPreSleepProcessing()`.
 *
 * Design split:
 * - Application loop decides whether to invoke PM on the current iteration
 *   (checking any application peripherals such as UART TX, DMA, or Flash).
 * - Mode `query_deep_sleep` callback decides whether Deep Sleep is allowed or
 *   ROM should fall back to low-frequency WFI (LLE has its own clock domain, so
 *   WFI is safe during active RF).
 */
#ifndef RT_PM_H
#define RT_PM_H

#include <stdint.h>
#include "rt_noos.h"

/** Unbounded sleep cycle budget (wakeup governed by `platform_set_timer()` / GPIO / BLE). */
#define RT_PM_SLEEP_FOREVER     ((uint32_t)-1)

/**
 * @brief Diagnostic counters for Deep Sleep and gated sleep skips.
 */
typedef struct
{
    uint32_t before_cnt;             /**< Number of `BEFORE_DEEP_SLEEP` executions. */
    uint32_t wakeup_normal_cnt;      /**< Number of normal Deep Sleep wakeups. */
    uint32_t wakeup_aborted_cnt;     /**< Number of aborted wakeups after sleep prep. */
    uint32_t aborted_unprepared_cnt; /**< Wakeup callbacks fired without prior sleep prep. */
    uint32_t ble_only_wakeup_cnt;    /**< BLE-only sleep wakeups (MCU domain stayed on). */
    uint32_t sleep_skip_cnt;         /**< Skipped sleep attempts when Platform returned 0 cycles. */
    uint8_t  last_wakeup_mode;       /**< `info->mode` from the most recent normal wakeup. */
} rt_pm_stats_t;

/**
 * @brief Board-level sleep/wakeup hooks registered once via `rt_pm_init()`.
 *
 * Keeps `rt_pm` independent of board peripherals and customer `app_main.c`.
 * Peripheral readiness checks belong in the application loop before invoking PM.
 */
typedef struct
{
    /** Called right before GPIO retention is latched; power down peripherals & arm wakeup IOs. */
    void (*before_sleep)(void);
    /** Called right after GPIO retention is released; @p reason is `PLATFORM_WAKEUP_REASON_*`. */
    void (*after_wakeup)(uint8_t reason);
} rt_pm_board_ops_t;

/** Internal hook registered by `rt_mode` to supply mode-specific `PLATFORM_ALLOW_*` flags. */
typedef uint32_t (*f_rt_pm_mode_query_cb)(void);

/**
 * @brief Application-level Deep Sleep permission callback.
 *
 * Invoked inside `PLATFORM_CB_EVT_QUERY_DEEP_SLEEP_ALLOWED` (under `PRIMASK=1`)
 * after the active mode confirms Deep Sleep is structurally safe (not switching,
 * not USB, LLE idle). Must be fast, non-blocking, and ideally placed in `_RAM_CODE_`.
 *
 * @return Non-zero (1) to allow Deep Sleep; 0 to disallow Deep Sleep so ROM
 *         automatically falls back to low-frequency WFI.
 */
typedef uint8_t (*f_rt_pm_sleep_allowed_cb)(void);

/**
 * @brief Fast, division-free conversion from microseconds to 32.768 kHz LP cycles.
 *
 * Uses Q32 fixed-point multiply (`32768 / 1000000 ~= 140737488 / 2^32`, single `UMULL`),
 * zero float, zero division, and conservative rounding (never oversleeps).
 *
 * @param us  Duration in microseconds.
 * @return Equivalent 32.768 kHz cycles.
 */
static inline uint32_t rt_pm_us_to_cycles(uint32_t us)
{
    return (uint32_t)(((uint64_t)us * 140737488ull) >> 32);
}

/**
 * @brief Initialize PM state and bind board hardware hooks.
 * @param ops  Pointer to static `rt_pm_board_ops_t` descriptor (must remain valid).
 */
void rt_pm_init(const rt_pm_board_ops_t *ops);

/**
 * @brief Register the active-mode Deep Sleep query callback (called by `rt_mode_init()`).
 * @param cb  Callback returning `PLATFORM_ALLOW_*` bitmask or 0.
 */
void rt_pm_set_mode_query_cb(f_rt_pm_mode_query_cb cb);

/**
 * @brief Register an optional application callback that chooses WFI vs. Deep Sleep.
 *
 * When registered, Deep Sleep is only entered if BOTH the active mode and @p cb allow it;
 * returning 0 from @p cb makes ROM `sysPreSleepProcessing()` fall back to low-frequency WFI.
 * Pass NULL (default) to let the active mode decide without extra application gating.
 *
 * @param cb  Application sleep-allowed callback (or NULL to clear).
 */
void rt_pm_set_user_sleep_allowed_cb(f_rt_pm_sleep_allowed_cb cb);

/**
 * @brief  Get read-only pointer to PM diagnostic counters.
 * @return Pointer to internal `rt_pm_stats_t`.
 */
const rt_pm_stats_t *rt_pm_get_stats(void);

/**
 * @brief Enter low-PLL WFI (~6.1 MHz) for RF modes (BLE / 2.4G), then restore 384 MHz PLL.
 *
 * Disables IRQs, re-evaluates @p can_wfi to close wakeup races, executes `__WFI()`,
 * restores PLL frequency, and restores PRIMASK.
 *
 * @param can_wfi  Optional final check run with IRQs disabled; return 0 to skip WFI.
 */
void rt_pm_wfi_rf(f_rt_can_sleep_cb can_wfi);

/**
 * @brief Enter USB-safe low-frequency WFI (keeps PLL at 384 MHz / USB 48 MHz intact).
 *
 * Divides HCLK/Flash to `PLL_DIV_15` during `__WFI()` and restores `DIV_3` / `DIV_5`
 * upon wakeup. Intended for USB Suspend idle waits.
 *
 * @param can_wfi  Optional final check run with IRQs disabled; return 0 to skip WFI.
 */
void rt_pm_wfi_usb(f_rt_can_sleep_cb can_wfi);

/**
 * @brief One-line idle power-management helper for 2.4G bare-metal `while(1)` loops.
 *
 * - If @p deep_sleep_en is 0: enters low-PLL WFI directly via `rt_pm_wfi_rf()` with zero
 *   Controller scheduling overhead and returns 0.
 * - If @p deep_sleep_en is 1: checks Host queue, runs `rt_noos_platform_maintenance()`,
 *   and invokes `rt_noos_enter_platform_sleep(max_cycles, can_sleep)`. When Deep Sleep is
 *   disallowed by `query_deep_sleep` (e.g. LLE busy) or 32K calibration is running, ROM
 *   automatically falls back to low-PLL WFI bounded by `platform_sleep_timer`.
 *
 * @param deep_sleep_en  0 = active mode (direct low-PLL WFI), 1 = Platform maintenance & sleep.
 * @param max_cycles     Maximum sleep budget in 32k cycles (`RT_PM_SLEEP_FOREVER` for
 *                       `platform_set_timer()` / GPIO wakeup, or a finite bound in cycles).
 * @param can_sleep      Optional final event-race check run with IRQs disabled.
 * @return 1 if Host messages became pending (caller must break out of its `while(1)` loop once to drain);
 *         0 otherwise.
 */
uint8_t rt_pm_24g_idle(uint8_t deep_sleep_en,
                       uint32_t max_cycles,
                       f_rt_can_sleep_cb can_sleep);

/**
 * @brief Enter Platform sleep from BLE idle context (`RT_PM_SLEEP_FOREVER`).
 */
void rt_pm_ble_idle(void);

/* ---- Platform event callbacks (register directly in main.c evt_cb_table) ---- */

/** `PLATFORM_CB_EVT_QUERY_DEEP_SLEEP_ALLOWED` handler. */
uint32_t rt_pm_query_deep_sleep_allowed(void *dummy, void *user_data);

/** `PLATFORM_CB_EVT_BEFORE_DEEP_SLEEP` handler (latches GPIO retention and tracks prep state). */
uint32_t rt_pm_before_deep_sleep(void *data, void *user_data);

/** `PLATFORM_CB_EVT_ON_DEEP_SLEEP_WAKEUP` handler (paired with `before_deep_sleep`). */
uint32_t rt_pm_on_deep_sleep_wakeup(void *data, void *user_data);

/** `PLATFORM_CB_EVT_IDLE_PROC` handler (low-PLL WFI shared with BLE Platform idle). */
uint32_t rt_pm_idle_proc(void *dummy, void *user_data);

#endif
