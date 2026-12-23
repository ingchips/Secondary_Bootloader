/**
 * @file    rt_noos.h
 * @brief   NoOS runtime driver and low-level Platform sleep/maintenance primitives.
 *
 * Implements the ING20xx ROM Platform `gen_os_driver_t` without FreeRTOS:
 * - Dispatches BLE Host messages via a lock-safe ring queue.
 * - Hands CPU execution to a registered bare-metal while(1) entry when in
 *   2.4G / USB mode.
 * - Exposes on-demand Controller maintenance and in-place Deep Sleep primitives
 *   consumed by `rt_pm` and `rt_mode`.
 *
 * @note Application code should normally call `rt_pm` and `rt_mode` APIs rather
 *       than invoking `rt_noos_*` directly.
 * @note SysTick contract: Under NoOS (Companion v20.4.49+), SysTick is privately
 *       owned by Platform (`platform_sleep_timer`) to guarantee WFI wakeups during
 *       32K RC calibration. External/application code must NOT read or configure
 *       SysTick registers; use `platform_get_us_time()`, `platform_set_timer()`, or
 *       a general-purpose hardware timer instead.
 */
#ifndef RT_NOOS_H
#define RT_NOOS_H

#include <stdint.h>

/** Bare-metal mode loop entry function (returns when switching mode or yielding to Host). */
typedef void (*f_rt_bare_entry)(void);

/** Idle callback invoked in BLE mode when no Controller/Host work is pending. */
typedef void (*f_rt_idle_cb)(void);

/**
 * @brief  Re-check callback invoked inside the critical section right before sleep/WFI.
 * @return Non-zero if sleeping is still safe; 0 to abort sleep immediately.
 */
typedef uint8_t (*f_rt_can_sleep_cb)(void);

/** Safety-net callback invoked right after `platform_post_sleep_processing()`. */
typedef void (*f_rt_post_sleep_cb)(void);

/**
 * @brief Register or clear the bare-metal mode entry.
 * @param entry  Mode while(1) entry for 2.4G/USB, or NULL to run the BLE Host loop.
 */
void rt_noos_set_bare_entry(f_rt_bare_entry entry);

/**
 * @brief Register the idle callback executed in BLE mode when queues are empty.
 * @param cb  Idle handler (typically polls console/app_main_loop and calls `rt_pm_ble_idle()`).
 */
void rt_noos_set_ble_idle_cb(f_rt_idle_cb cb);

/**
 * @brief Register a post-sleep verification hook invoked inside critical section.
 * @param cb  Callback used by `rt_pm` to guarantee paired retention release on abnormal exit.
 */
void rt_noos_set_post_sleep_cb(f_rt_post_sleep_cb cb);

/**
 * @brief  Check whether the BLE Host message queue has pending items.
 * @return 1 if at least one Host message is queued, 0 otherwise.
 */
uint8_t rt_noos_has_pending_host_msg(void);

/**
 * @brief Execute one round of Platform Controller maintenance (`platform_controller_run()`).
 *
 * Must be called during idle windows in 2.4G low-power mode so `platform_set_timer()`
 * callbacks and Controller sleep state machines can make progress.
 */
void rt_noos_platform_maintenance(void);

/**
 * @brief Attempt to enter Platform in-place Deep Sleep for up to @p max_cycles 32k ticks.
 *
 * Runs `platform_pre_suppress_cycles_and_sleep_processing()`, validates pending Host/Ctrl
 * events and @p can_sleep inside a critical section, then executes pre/post sleep hooks
 * and `platform_os_idle_resumed_hook()` (which also drives periodic 32k RC calibration).
 *
 * @param max_cycles  Maximum sleep duration in 32768 Hz cycles (`(uint32_t)-1` for BLE).
 * @param can_sleep   Optional final busy check run with IRQs disabled (may be NULL).
 * @return  0  Sleep procedure ran (normal wakeup or Platform-aborted wakeup).
 * @return  1  Skipped because approved sleep window was < 100 cycles (~3 ms).
 * @return -1  Skipped because a Host message, Controller event, or @p can_sleep was busy.
 */
int rt_noos_enter_platform_sleep(uint32_t max_cycles, f_rt_can_sleep_cb can_sleep);

#endif
