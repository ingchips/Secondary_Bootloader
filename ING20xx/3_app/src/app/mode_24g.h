/**
 * @file    mode_24g.h
 * @brief   2.4G bare-metal `while(1)` mode module and Stage 1A low-power control APIs.
 *
 * Registers `RT_MODE_24G` with `rt_mode`. While active (`mode_24g_is_lowpower() == 0`),
 * holds `RT_PM_LOCK_USER_ACTIVE` and uses low-PLL WFI on idle. When low-power is enabled,
 * releases the active lock and delegates idle maintenance & Deep Sleep to `rt_pm_24g_idle()`.
 *
 * Customer business logic (keyboard/mouse scan, custom ESB protocol) should be added
 * inside `mode_24g_run()` and `mode_24g_can_sleep()` in `mode_24g.c`.
 */
#ifndef MODE_24G_H
#define MODE_24G_H

#include <stdint.h>

/**
 * @brief Register the 2.4G mode descriptor (`RT_MODE_24G`) with `rt_mode`.
 */
void mode_24g_register(void);

/**
 * @brief Enable 2.4G periodic Deep Sleep mode (500 ms timer wake + release `RT_PM_LOCK_USER_ACTIVE`).
 *
 * Ignored if not currently in `RT_MODE_24G` or already in low-power mode.
 */
void mode_24g_lowpower_enable(void);

/**
 * @brief Disable 2.4G Deep Sleep mode, cancel periodic wakeup timer, and re-acquire active lock.
 */
void mode_24g_lowpower_disable(void);

/**
 * @brief  Query whether 2.4G Deep Sleep mode is currently enabled.
 * @return 1 if Deep Sleep mode is enabled, 0 if active (WFI-only) mode.
 */
uint8_t mode_24g_is_lowpower(void);

/**
 * @brief Print 2.4G wakeup tick timing and `rt_pm` diagnostic counters to UART0.
 */
void mode_24g_print_stats(void);

/**
 * @brief Run the `<100` cycles (~3 ms) short-window guard self-test (no WFI hang check).
 */
void mode_24g_test_short_window(void);

#endif
