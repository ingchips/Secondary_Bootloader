/**
 * @file    mode_24g.h
 * @brief   2.4G bare-metal `while(1)` mode module and low-power control APIs.
 *
 * Registers `RT_MODE_24G` with `rt_mode`. While active, uses direct low-PLL WFI on idle
 * without Controller scheduling. When low-power is enabled, delegates maintenance & Deep
 * Sleep (with automatic ROM WFI fallback when LLE is busy) to `rt_pm_24g_idle()`.
 *
 * Customer business logic (keyboard/mouse scan, peripheral busy checks, custom ESB
 * protocol) should be placed inside `mode_24g_run()` in `mode_24g.c`.
 */
#ifndef MODE_24G_H
#define MODE_24G_H

#include <stdint.h>

/**
 * @brief Register the 2.4G mode descriptor (`RT_MODE_24G`) with `rt_mode`.
 */
void mode_24g_register(void);

/**
 * @brief Enable 2.4G periodic Deep Sleep mode (500 ms `platform_set_timer()` wake).
 *
 * Ignored if not currently in `RT_MODE_24G` or already in low-power mode.
 */
void mode_24g_lowpower_enable(void);

/**
 * @brief Disable 2.4G Deep Sleep mode and cancel the periodic wakeup timer.
 */
void mode_24g_lowpower_disable(void);

/**
 * @brief Print 2.4G wakeup tick timing and `rt_pm` diagnostic counters to UART0.
 */
void mode_24g_print_stats(void);

/**
 * @brief Run the short-window (<100 cycles / ~2 ms) WFI fallback self-test.
 */
void mode_24g_test_short_window(void);

#endif
