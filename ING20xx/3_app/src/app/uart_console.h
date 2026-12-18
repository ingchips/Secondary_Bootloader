#ifndef UART_CONSOLE_H
#define UART_CONSOLE_H

#include <stdint.h>

void console_rx_data(const char *d, const uint8_t len);
uint8_t *console_get_clear_tx_data(uint16_t *len);
void loop_uart_console(void);
uint8_t uart_console_has_pending(void);

#endif
