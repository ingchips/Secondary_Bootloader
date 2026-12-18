/**
 * @file    mode_ble.h
 * @brief   BLE profile, HCI/GATT event handler, and `RT_MODE_BLE` registration.
 *
 * Initializes BLE Host callbacks via `setup_profile()` and notifies the application
 * once `HCI_STATE_WORKING` is reached so the initial mode (`rt_mode_start`) can begin.
 * In `RT_MODE_BLE`, CPU execution remains inside the NoOS Host/Platform loop and uses
 * `rt_pm_ble_idle()` when idle.
 */
#ifndef MODE_BLE_H
#define MODE_BLE_H

#include <stdint.h>

/** Callback invoked once when BLE Host reaches `HCI_STATE_WORKING` after boot. */
typedef void (*f_ble_ready_cb)(void);

/**
 * @brief Register the one-shot startup callback invoked on first `HCI_STATE_WORKING`.
 * @param cb  Application startup hook that registers and starts `rt_mode`.
 */
void mode_ble_set_ready_cb(f_ble_ready_cb cb);

/**
 * @brief Register `RT_MODE_BLE` with `rt_mode` and bind the BLE idle callback to `rt_noos`.
 */
void mode_ble_register(void);

/**
 * @brief Configure legacy connectable/scannable extended advertising and start advertising.
 */
void mode_ble_start_adv(void);

/**
 * @brief Platform `PLATFORM_CB_EVT_PROFILE_INIT` callback initializing BLE ATT/HCI handlers.
 * @param data       Unused Platform parameter.
 * @param user_data  Unused user context.
 * @return 0 on success.
 */
uint32_t setup_profile(void *data, void *user_data);

#endif
