/**
 * @file    mode_ble.h
 * @brief   BLE profile, HCI/SM/GATT event handler, and asynchronous `RT_MODE_BLE` lifecycle.
 *
 * Implements clean asynchronous BLE exit (`disconnect -> stop adv -> disable SM &
 * wait SM_EVENT_IRK_DHK_RESULT -> drain Host queue`) before handing control to 2.4G/USB,
 * and clean asynchronous BLE entry (`btstack_reset() -> HCI_RESET complete -> invalidate
 * ESB EM pointers -> enable SM -> start adv`) when returning from 2.4G.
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
 * @brief Platform `PLATFORM_CB_EVT_PROFILE_INIT` callback initializing BLE ATT/HCI/SM handlers.
 * @param data       Unused Platform parameter.
 * @param user_data  Unused user context.
 * @return 0 on success.
 */
uint32_t setup_profile(void *data, void *user_data);

#endif
