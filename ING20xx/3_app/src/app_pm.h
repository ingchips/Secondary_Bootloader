#ifndef APP_PM_H
#define APP_PM_H

#include <stdint.h>
#include "noos_impl.h"

typedef enum
{
    PM_LOCK_RADIO_TX      = (1u << 0),
    PM_LOCK_RADIO_RX      = (1u << 1),
    PM_LOCK_RADIO_RESTORE = (1u << 2),
    PM_LOCK_UART_TX       = (1u << 3),
    PM_LOCK_USB           = (1u << 4),
    PM_LOCK_MODE_SWITCH   = (1u << 5),
    PM_LOCK_USER_ACTIVE   = (1u << 6),
} app_pm_lock_t;

typedef struct
{
    uint32_t before_cnt;
    uint32_t wakeup_normal_cnt;
    uint32_t wakeup_aborted_cnt;
    uint32_t aborted_unprepared_cnt;
    uint32_t ble_only_wakeup_cnt;
    uint32_t short_window_skip_cnt;
    uint8_t  last_wakeup_mode;
} app_pm_stats_t;

void app_pm_init(void);
void app_pm_lock(uint32_t mask);
void app_pm_unlock(uint32_t mask);
uint32_t app_pm_get_locks(void);
uint8_t app_pm_can_deep_sleep(void);
void app_pm_lowfreq_wfi(f_noos_can_sleep_cb can_wfi);
void app_pm_try_sleep(uint32_t max_cycles, uint8_t has_armed_wakeup_irq, f_noos_can_sleep_cb can_sleep);
void app_pm_post_sleep_check(void);
const app_pm_stats_t *app_pm_get_stats(void);

/* Platform deep-sleep event callbacks (registered in main.c). */
uint32_t app_pm_query_deep_sleep_allowed(void *dummy, void *user_data);
uint32_t app_pm_before_deep_sleep(void *data, void *user_data);
uint32_t app_pm_on_deep_sleep_wakeup(void *data, void *user_data);

#endif
