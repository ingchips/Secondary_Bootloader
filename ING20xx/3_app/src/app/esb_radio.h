/**
 * @file    esb_radio.h
 * @brief   ESB 2.4G radio transceiver wrapper with Stage 1B Companion LLE ownership handoff.
 *
 * Encapsulates ING20xx ESB initialization, packet transmission, TX-done polling,
 * Companion `platform_lle_set_owner()` / `platform_lle_acquire_fact()` handoff,
 * and EM pointer invalidation across `btstack_reset()`.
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
 * @return `PLATFORM_LLE_OK` if TX started, `PLATFORM_LLE_ERR_BUSY` otherwise.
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
 * @brief Acquire FACT and re-initialize the idle ESB radio from the IRQ-enabled main loop.
 * @return `PLATFORM_LLE_OK` on success, negative `platform_lle_status_t` on FACT error.
 */
int esb_radio_wakeup_resume(void);

#endif
