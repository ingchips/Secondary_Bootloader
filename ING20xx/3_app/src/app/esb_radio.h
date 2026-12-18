#ifndef ESB_RADIO_H
#define ESB_RADIO_H

#include <stdint.h>
#include "ing_esb_920.h"

ingesb_status_t esb_radio_start(void);
void esb_radio_stop(void);
void esb_radio_send_test(void);
void esb_radio_poll(void);
uint8_t esb_radio_is_idle(void);
uint8_t esb_radio_has_pending_evt(void);
void esb_radio_lle_init_patch(void);

#endif
