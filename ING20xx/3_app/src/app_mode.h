#ifndef APP_MODE__H
#define APP_MODE__H

#include <stdint.h>

typedef enum
{
    APP_MODE_INVALID,
    APP_MODE_BLE,
    APP_MODE_24G,
    APP_MODE_USB,
} app_mode_e;

typedef struct{
    uint8_t current_mode;  	// 当前模式，参考： app_mode_e
    uint8_t expect_mode;   	// 期望切换到的模式，参考： app_mode_e
    uint8_t switch_state;  	// 模式切换的当前状态，参考：  app_switch_state_e
} app_mode_observer_t;

uint8_t app_mode_get(void);


#endif