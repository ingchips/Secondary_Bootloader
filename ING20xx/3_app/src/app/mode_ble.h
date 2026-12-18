#ifndef MODE_BLE_H
#define MODE_BLE_H

#include <stdint.h>

typedef void (*f_ble_ready_cb)(void);

void mode_ble_set_ready_cb(f_ble_ready_cb cb);
void mode_ble_register(void);
void mode_ble_start_adv(void);
uint32_t setup_profile(void *data, void *user_data);

#endif
