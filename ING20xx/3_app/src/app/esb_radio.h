/**
 * @file    esb_radio.h
 * @brief   ESB 2.4G radio transceiver wrapper with Stage 1B Companion LLE ownership handoff.
 *
 * Encapsulates ING20xx ESB initialization, packet transmission, TX-done polling,
 * Companion `platform_lle_set_owner()` / `platform_lle_acquire_fact()` handoff,
 * post-Deep-Sleep `esb_need_restore` ISR guard, and EM pointer invalidation across
 * `btstack_reset()`.
 */
#ifndef ESB_RADIO_H
#define ESB_RADIO_H

#include <stdint.h>
#include "ing_esb_920.h"

/**
 * @brief Acquire FACT, claim `PLATFORM_LLE_OWNER_EXT_24G`, initialize ESB, and send one test packet.
 * @return `INGESB_SUCCESS` on success, or an ESB error code.
 */
ingesb_status_t esb_radio_start(void);

/**
 * @brief Stop ESB, release LLE hardware, hand ownership back to `PLATFORM_LLE_OWNER_BLE`.
 *
 * Acquires FACT before touching LLE registers. If 32K RC calibration is running,
 * returns `PLATFORM_LLE_ERR_BUSY` without altering `comm_mode` or LLE ownership so
 * the caller can retry cleanly once calibration finishes.
 *
 * @return `PLATFORM_LLE_OK` on clean stop, `PLATFORM_LLE_ERR_BUSY` while calibrating,
 *         or another negative `platform_lle_status_t` on FACT error.
 */
int esb_radio_stop(void);

/**
 * @brief  Check whether 2.4G has touched LLE/Controller heap since the last `btstack_reset()`.
 * @return 1 if BLE must execute `btstack_reset()` before resuming (even across `2.4G -> USB -> BLE`),
 *         0 otherwise.
 */
uint8_t esb_radio_needs_ble_reset(void);

/**
 * @brief Clear cached ESB EM pointers without calling `ll_free()`, and mark BLE reset done.
 *
 * Call after `btstack_reset()` completes (`HCI_RESET` Command Complete) so the next
 * switch to 2.4G re-allocates EM buffers cleanly from the reset Controller heap.
 */
void esb_radio_invalidate_em_ptrs(void);

/**
 * @brief Start a single non-blocking ESB test packet transmission.
 *
 * Automatically restores ESB LLE registers via `esb_radio_restore_if_needed()` if the
 * chip just woke up from Deep Sleep.
 *
 * @return `PLATFORM_LLE_OK` if TX started, `PLATFORM_LLE_ERR_BUSY` if deferred
 *         (e.g. 32K RC calibration running), or another negative status on error.
 */
int esb_radio_send_test(void);

/**
 * @brief Poll ESB completion flag set by the RF ISR.
 */
void esb_radio_poll(void);

/**
 * @brief  Check whether the ESB transceiver state machine is idle.
 * @return 1 if idle (or not currently in ESB mode), 0 if TX/RX is active.
 */
uint8_t esb_radio_is_idle(void);

/**
 * @brief  Check whether an ESB ISR completion event is waiting to be polled.
 * @return 1 if a completion event is pending, 0 otherwise.
 */
uint8_t esb_radio_has_pending_evt(void);

/**
 * @brief Notify ESB of a Deep Sleep wakeup (invoked from `board_after_wakeup` under `PRIMASK=1`).
 *
 * Marks `esb_need_restore = 1` on `PLATFORM_WAKEUP_REASON_NORMAL` while `EXT_24G` owns LLE,
 * covering the early interrupt window before `esb_radio_restore_if_needed()` runs.
 *
 * @param reason  Wakeup reason (`PLATFORM_WAKEUP_REASON_NORMAL` or `PLATFORM_WAKEUP_REASON_ABORTED`).
 */
void esb_radio_on_deep_sleep_wakeup(uint8_t reason);

/**
 * @brief Acquire FACT via Companion and re-initialize ESB LLE registers if needed after Deep Sleep.
 * @return 0 on success (or no restore needed), negative `platform_lle_status_t` on FACT error.
 */
int esb_radio_restore_if_needed(void);

#endif
