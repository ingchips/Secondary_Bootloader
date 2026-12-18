/**
 * @file    esb_radio.h
 * @brief   ESB 2.4G radio transceiver wrapper with automatic `RT_PM_LOCK_RADIO_TX` handling.
 *
 * Encapsulates ING20xx ESB initialization, packet transmission, TX-done polling,
 * and post-Deep-Sleep LLE recovery. Automatically acquires `RT_PM_LOCK_RADIO_TX`
 * on TX start and releases it in `esb_radio_poll()` or on error/stop.
 */
#ifndef ESB_RADIO_H
#define ESB_RADIO_H

#include <stdint.h>
#include "ing_esb_920.h"

/**
 * @brief Switch LLE to ESB mode (on first call) and transmit an initial test packet.
 * @return `INGESB_SUCCESS` on success, or an ESB error code.
 */
ingesb_status_t esb_radio_start(void);

/**
 * @brief Stop ESB operation, hand LLE back to BLE state, and release `RT_PM_LOCK_RADIO_TX`.
 */
void esb_radio_stop(void);

/**
 * @brief Start a single non-blocking ESB test packet transmission.
 *
 * Locks `RT_PM_LOCK_RADIO_TX`; caller must periodically invoke `esb_radio_poll()`
 * from the 2.4G `while(1)` loop to finalize TX and unlock PM.
 */
void esb_radio_send_test(void);

/**
 * @brief Poll ESB completion flag set by the RF ISR and release `RT_PM_LOCK_RADIO_TX`.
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
 * @brief Wait for Full Active (FACT) power state and re-initialize ESB LLE registers.
 *
 * Required after Deep Sleep wakeup before issuing a new ESB TX/RX.
 */
void esb_radio_lle_init_patch(void);

#endif
