#ifndef __BSP_TIMER_H__
#define __BSP_TIMER_H__

#include <stdint.h>
#include "profile.h"

typedef void (*bsp_timer_irq_callback)(void);
typedef void (*bsp_timer_update_callback)(uint32_t interval_us);

void bsp_timer_init(void);
void bsp_timer_uninit(void);
void bsp_timer_start(uint16_t freq, uint8_t is_update);
void bsp_timer_update_do(void);
void bsp_timer_wakeup_resume(void);
void bsp_timer_callback_register(bsp_timer_irq_callback irq_cb, bsp_timer_update_callback update_cb);

#endif