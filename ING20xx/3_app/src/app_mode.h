#ifndef APP_MODE__H
#define APP_MODE__H

#include "profile.h"

typedef enum
{
    APP_MODE_INVALID,
    APP_MODE_BLE,
    APP_MODE_24G,
    APP_MODE_USB,
} app_mode_e;

app_mode_e app_mode_get(void);
void app_mode_init(void);
void app_mode_request_switch(app_mode_e mode);
uint8_t app_mode_switch_pending(void);
void app_lowpower_enable(void);
void app_lowpower_disable(void);
uint8_t app_is_lowpower(void);
void app_mode_print_stats(void);
void app_mode_test_short_window(void);

#endif
