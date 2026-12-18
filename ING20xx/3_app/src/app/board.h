#ifndef BOARD_H
#define BOARD_H

#include <stdint.h>
#include "rt_pm.h"

void board_init(void);
void setup_peripherals(void);
uint32_t board_cb_putc(char *c, void *dummy);
const rt_pm_board_ops_t *board_get_pm_ops(void);

#endif
