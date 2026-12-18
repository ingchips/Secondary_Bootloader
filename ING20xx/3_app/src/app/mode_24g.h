#ifndef MODE_24G_H
#define MODE_24G_H

#include <stdint.h>

void mode_24g_register(void);
void mode_24g_lowpower_enable(void);
void mode_24g_lowpower_disable(void);
uint8_t mode_24g_is_lowpower(void);
void mode_24g_print_stats(void);
void mode_24g_test_short_window(void);

#endif
