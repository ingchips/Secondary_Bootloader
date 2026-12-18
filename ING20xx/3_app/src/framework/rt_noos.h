#ifndef RT_NOOS_H
#define RT_NOOS_H

#include <stdint.h>

typedef void (*f_rt_bare_entry)(void);
typedef void (*f_rt_idle_cb)(void);
typedef uint8_t (*f_rt_can_sleep_cb)(void);
typedef void (*f_rt_post_sleep_cb)(void);

void rt_noos_set_bare_entry(f_rt_bare_entry entry);
void rt_noos_set_ble_idle_cb(f_rt_idle_cb cb);
void rt_noos_set_post_sleep_cb(f_rt_post_sleep_cb cb);
uint8_t rt_noos_has_pending_host_msg(void);
void rt_noos_platform_maintenance(void);

/* Returns: 0 = sleep path ran, 1 = skipped (cycles < 100), -1 = skipped (busy). */
int rt_noos_enter_platform_sleep(uint32_t max_cycles, f_rt_can_sleep_cb can_sleep);

#endif
