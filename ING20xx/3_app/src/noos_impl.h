#ifndef NOOS_IMPL_H
#define NOOS_IMPL_H

#include <stdint.h>

typedef void (*f_noos_bare_entry)(void);
typedef void (*f_noos_idle_cb)(void);
typedef uint8_t (*f_noos_can_sleep_cb)(void);
typedef void (*f_noos_post_sleep_cb)(void);

void noos_set_bare_entry(f_noos_bare_entry entry);
void noos_set_ble_idle_cb(f_noos_idle_cb cb);
void noos_set_post_sleep_cb(f_noos_post_sleep_cb cb);
uint8_t noos_has_pending_host_msg(void);
void noos_platform_maintenance(void);

/* Returns: 0 = sleep path ran, 1 = skipped (cycles < 100), -1 = skipped (busy). */
int noos_enter_platform_sleep(uint32_t max_cycles, f_noos_can_sleep_cb can_sleep);

#endif
