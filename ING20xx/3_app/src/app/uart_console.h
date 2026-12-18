/**
 * @file    uart_console.h
 * @brief   Non-blocking UART0 debug command-line interface for bare-metal modes.
 *
 * UART0 RX ISR feeds bytes via `console_rx_data()`; the active mode's main loop
 * executes complete CR/LF-terminated commands via `loop_uart_console()`.
 * Can be removed cleanly in production builds if serial CLI is not needed.
 */
#ifndef UART_CONSOLE_H
#define UART_CONSOLE_H

#include <stdint.h>

/**
 * @brief Feed received UART bytes into the command line buffer (safe to call from UART ISR).
 * @param d    Pointer to received byte buffer.
 * @param len  Number of bytes received.
 */
void console_rx_data(const char *d, const uint8_t len);

/**
 * @brief  Retrieve and clear buffered console response data (for optional GATT/USB forwarding).
 * @param  len  Output parameter receiving the number of valid bytes.
 * @return Pointer to internal TX buffer.
 */
uint8_t *console_get_clear_tx_data(uint16_t *len);

/**
 * @brief Process one pending command line if received; call from the active main loop.
 */
void loop_uart_console(void);

/**
 * @brief  Check whether a complete command line is waiting to be executed.
 * @return 1 if pending (blocks WFI/Deep Sleep until handled), 0 otherwise.
 */
uint8_t uart_console_has_pending(void);

#endif
