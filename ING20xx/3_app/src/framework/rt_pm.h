#ifndef RT_PM_H
#define RT_PM_H

#include <stdint.h>
#include "rt_noos.h"

typedef enum
{
    RT_PM_LOCK_RADIO_TX      = (1u << 0),
    RT_PM_LOCK_RADIO_RX      = (1u << 1),
    RT_PM_LOCK_RADIO_RESTORE = (1u << 2),
    RT_PM_LOCK_UART_TX       = (1u << 3),
    RT_PM_LOCK_USB           = (1u << 4),
    RT_PM_LOCK_MODE_SWITCH   = (1u << 5),
    RT_PM_LOCK_USER_ACTIVE   = (1u << 6),
} rt_pm_lock_t;

typedef struct
{
    uint32_t before_cnt;
    uint32_t wakeup_normal_cnt;
    uint32_t wakeup_aborted_cnt;
    uint32_t aborted_unprepared_cnt;
    uint32_t ble_only_wakeup_cnt;
    uint32_t short_window_skip_cnt;
    uint8_t  last_wakeup_mode;
} rt_pm_stats_t;

typedef struct
{
    uint8_t (*can_sleep)(void);
    void (*before_sleep)(void);
    void (*after_wakeup)(uint8_t reason);
} rt_pm_board_ops_t;

typedef uint32_t (*f_rt_pm_mode_query_cb)(void);

void rt_pm_init(const rt_pm_board_ops_t *ops);
void rt_pm_set_mode_query_cb(f_rt_pm_mode_query_cb cb);

void rt_pm_lock(uint32_t mask);
void rt_pm_unlock(uint32_t mask);
uint32_t rt_pm_get_locks(void);
uint8_t rt_pm_can_deep_sleep(void);
const rt_pm_stats_t *rt_pm_get_stats(void);

/* Unified low-frequency WFI helpers (RF low-PLL / USB 48MHz-safe). */
void rt_pm_wfi_rf(f_rt_can_sleep_cb can_wfi);
void rt_pm_wfi_usb(f_rt_can_sleep_cb can_wfi);

/* Low-level sleep attempt (also used by short-window self-test). */
void rt_pm_try_sleep(uint32_t max_cycles, uint8_t has_armed_wakeup_irq, f_rt_can_sleep_cb can_sleep);

/* One-line 2.4G idle handler: runs maintenance + deep sleep or low-freq WFI.
 * Returns 1 if Host messages are pending (caller should yield/break bare loop). */
uint8_t rt_pm_24g_idle(uint8_t deep_sleep_en,
                       uint64_t next_deadline_us,
                       uint8_t timer_armed,
                       f_rt_can_sleep_cb can_sleep);

/* BLE idle sleep helper. */
void rt_pm_ble_idle(void);

/* Platform event callbacks (register directly in evt_cb_table). */
uint32_t rt_pm_query_deep_sleep_allowed(void *dummy, void *user_data);
uint32_t rt_pm_before_deep_sleep(void *data, void *user_data);
uint32_t rt_pm_on_deep_sleep_wakeup(void *data, void *user_data);
uint32_t rt_pm_idle_proc(void *dummy, void *user_data);

#endif
