/**
 * @file    rt_pm.h
 * @brief   Unified Power Management (PM) layer for BLE, 2.4G, and USB modes.
 *
 * Responsibilities:
 * - Bitmask-based PM locks (`rt_pm_lock` / `rt_pm_unlock`) preventing Deep Sleep
 *   while active peripherals, RF transactions, or user tasks are running.
 * - Single, unified low-frequency WFI implementations for RF (`rt_pm_wfi_rf`)
 *   and USB (`rt_pm_wfi_usb`).
 * - Paired `BEFORE_DEEP_SLEEP` / `ON_DEEP_SLEEP_WAKEUP` state machine ensuring
 *   GPIO retention is always released even when Deep Sleep is aborted.
 * - One-line idle entry (`rt_pm_24g_idle`) hiding maintenance, deadline math,
 *   short-window protection, and WFI fallback from customer 2.4G loops.
 *
 * Typical usage:
 * @code
 *   // 1. At startup (main.c):
 *   rt_pm_init(board_get_pm_ops());
 *
 *   // 2. Around active work / RF TX:
 *   rt_pm_lock(RT_PM_LOCK_RADIO_TX);
 *   esb_start_tx(...);
 *   // ... on TX complete:
 *   rt_pm_unlock(RT_PM_LOCK_RADIO_TX);
 *
 *   // 3. At the end of a 2.4G bare-metal while(1) iteration:
 *   if (mode_24g_can_sleep()) {
 *       if (rt_pm_24g_idle(lowpower_en, next_deadline_us, timer_armed, mode_24g_can_sleep))
 *           break; // yield once to drain pending Host messages
 *   }
 * @endcode
 */
#ifndef RT_PM_H
#define RT_PM_H

#include <stdint.h>
#include "rt_noos.h"

/**
 * @brief Bitmask reasons that block Deep Sleep.
 *
 * Any non-zero bit inhibits Deep Sleep. Radio/mode-switch locks also prevent
 * low-frequency WFI inside `rt_pm_try_sleep()`. Always pair `rt_pm_lock()` and
 * `rt_pm_unlock()`, including error and timeout paths.
 */
typedef enum
{
    RT_PM_LOCK_RADIO_TX      = (1u << 0), /**< Active 2.4G TX transaction in progress. */
    RT_PM_LOCK_RADIO_RX      = (1u << 1), /**< Active 2.4G RX window in progress. */
    RT_PM_LOCK_RADIO_RESTORE = (1u << 2), /**< LLE/RF hardware restore after Deep Sleep. */
    RT_PM_LOCK_UART_TX       = (1u << 3), /**< Pending UART transmission. */
    RT_PM_LOCK_USB           = (1u << 4), /**< USB mode active (Deep Sleep forbidden). */
    RT_PM_LOCK_MODE_SWITCH   = (1u << 5), /**< Mode transition in progress. */
    RT_PM_LOCK_USER_ACTIVE   = (1u << 6), /**< User application active (use WFI only). */
} rt_pm_lock_t;

/**
 * @brief Diagnostic counters for Deep Sleep and short-window behavior.
 */
typedef struct
{
    uint32_t before_cnt;             /**< Number of `BEFORE_DEEP_SLEEP` executions. */
    uint32_t wakeup_normal_cnt;      /**< Number of normal Deep Sleep wakeups. */
    uint32_t wakeup_aborted_cnt;     /**< Number of aborted wakeups after sleep prep. */
    uint32_t aborted_unprepared_cnt; /**< Wakeup callbacks fired without prior sleep prep. */
    uint32_t ble_only_wakeup_cnt;    /**< BLE-only sleep wakeups (MCU domain stayed on). */
    uint32_t short_window_skip_cnt;  /**< Skipped `<100` cycle windows with no armed IRQ. */
    uint8_t  last_wakeup_mode;       /**< `info->mode` from the most recent normal wakeup. */
} rt_pm_stats_t;

/**
 * @brief Board-level hardware hooks registered once via `rt_pm_init()`.
 *
 * Keeps `rt_pm` independent of board peripherals and customer `app_main.c`.
 */
typedef struct
{
    /**
     * Optional hardware readiness check run BEFORE entering Platform sleep; return 1 if ready.
     * Intended for peripherals that drain without a wakeup IRQ (e.g. UART TX FIFO/BUSY) so
     * sleep does not fall back to a full-period SysTick WFI stall.
     */
    uint8_t (*can_sleep)(void);
    /** Called right before GPIO retention is latched; power down peripherals & arm wakeup IOs. */
    void (*before_sleep)(void);
    /** Called right after GPIO retention is released; @p reason is `PLATFORM_WAKEUP_REASON_*`. */
    void (*after_wakeup)(uint8_t reason);
} rt_pm_board_ops_t;

/** Internal hook registered by `rt_mode` to supply mode-specific `PLATFORM_ALLOW_*` flags. */
typedef uint32_t (*f_rt_pm_mode_query_cb)(void);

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
 * @brief Acquire one or more PM lock bits (IRQ-safe).
 * @param mask  Bitwise OR of `rt_pm_lock_t` values.
 */
void rt_pm_lock(uint32_t mask);

/**
 * @brief Release one or more PM lock bits (IRQ-safe).
 * @param mask  Bitwise OR of `rt_pm_lock_t` values.
 */
void rt_pm_unlock(uint32_t mask);

/**
 * @brief  Read the current PM lock bitmask.
 * @return Bitmask of currently held `rt_pm_lock_t` locks.
 */
uint32_t rt_pm_get_locks(void);

/**
 * @brief  Check whether all PM locks are released.
 * @return 1 if no locks are held (Deep Sleep allowed by locks), 0 otherwise.
 */
uint8_t rt_pm_can_deep_sleep(void);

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
 * @brief Low-level sleep dispatcher choosing Deep Sleep, low-PLL WFI, or busy-spin skip.
 *
 * When the Platform rejects Deep Sleep due to a `<100` cycle window (~3 ms), only
 * enters WFI if @p has_armed_wakeup_irq is non-zero; otherwise increments
 * `short_window_skip_cnt` and returns immediately so finite deadlines never hang.
 *
 * @param max_cycles            Maximum sleep duration in 32k ticks.
 * @param has_armed_wakeup_irq  1 if a hardware timer/IRQ is armed to wake from WFI, 0 otherwise.
 * @param can_sleep             Final busy check executed inside critical section.
 */
void rt_pm_try_sleep(uint32_t max_cycles, uint8_t has_armed_wakeup_irq, f_rt_can_sleep_cb can_sleep);

/**
 * @brief One-line idle power-management helper for 2.4G bare-metal `while(1)` loops.
 *
 * - If @p deep_sleep_en is 0: enters low-PLL WFI via `rt_pm_wfi_rf()` and returns 0.
 * - If @p deep_sleep_en is 1: checks Host queue, runs `rt_noos_platform_maintenance()`,
 *   converts @p next_deadline_us into bounded 32k cycles (clamped to 60 s), and invokes
 *   `rt_pm_try_sleep()`.
 *
 * @param deep_sleep_en     0 = active mode (WFI only), 1 = allow Platform maintenance & Deep Sleep.
 * @param next_deadline_us  Absolute `platform_get_us_time()` deadline of next wakeup (used when @p timer_armed != 0).
 * @param timer_armed       1 if a wakeup timer/IRQ is armed for @p next_deadline_us, 0 for GPIO-only wake.
 * @param can_sleep         Final busy check callback.
 * @return 1 if Host messages became pending (caller must break out of its `while(1)` loop once to drain);
 *         0 otherwise.
 */
uint8_t rt_pm_24g_idle(uint8_t deep_sleep_en,
                       uint64_t next_deadline_us,
                       uint8_t timer_armed,
                       f_rt_can_sleep_cb can_sleep);

/**
 * @brief Enter Platform sleep from BLE idle context (`max_cycles = -1`).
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
