/**
 * @file    board.h
 * @brief   Board-level clock, peripheral, and PM-hook bridge to vendor `app_main.c`.
 *
 * Centralizes SoC initialization (PLL, Flash clock, BOR, DCDC, UART0) and adapts
 * the vendor `app_main.c` hooks (`app_power_on_init`, `app_sys_sleep_prepare`,
 * `app_sys_wakeup_callback`, `app_hardware_init`) into `rt_pm_board_ops_t`.
 */
#ifndef BOARD_H
#define BOARD_H

#include <stdint.h>
#include "rt_pm.h"

/**
 * @brief Initialize SoC clocks, BOR, DCDC, base peripherals, and call `app_power_on_init()`.
 *
 * Must be called once during `app_main()` before `rt_pm_init()`.
 */
void board_init(void);

/**
 * @brief Re-initialize base board peripherals (UART0) at boot and after Deep Sleep wakeup.
 *
 * Exported with the original symbol name so `app_main.c` compatibility is preserved.
 */
void setup_peripherals(void);

/**
 * @brief Platform `PLATFORM_CB_EVT_PUTC` callback writing one character to UART0.
 * @param c      Pointer to character byte to transmit.
 * @param dummy  Unused user context.
 * @return 0 always.
 */
uint32_t board_cb_putc(char *c, void *dummy);

/**
 * @brief  Check whether the console UART0 transmitter is completely idle.
 * @return 1 if TX FIFO is empty and UART0 is not busy, 0 while draining.
 */
uint8_t board_uart_is_idle(void);

/**
 * @brief  Get the board PM callback table passed to `rt_pm_init()`.
 * @return Pointer to static `rt_pm_board_ops_t` descriptor.
 */
const rt_pm_board_ops_t *board_get_pm_ops(void);

#endif
