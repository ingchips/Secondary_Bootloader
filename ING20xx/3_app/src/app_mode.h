#ifndef APP_MODE__H
#define APP_MODE__H

typedef enum
{
    APP_MODE_INVALID,
    APP_MODE_BLE,
    APP_MODE_24G,
    APP_MODE_USB,
} app_mode_e;

app_mode_e app_mode_get(void);
void app_mode_switch(app_mode_e mode);
void app_mode_run(void);
void app_mode_init();

#endif
