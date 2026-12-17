#ifndef APP_ESB__H
#define APP_ESB__H

#include "ing_esb_920.h"

ingesb_status_t app_esb_start(void);
void app_esb_stop(void);
void app_esb_poll(void);
void ingesb_lle_init_patch(void);
void app_esb_send_test(void);
uint8_t app_24g_is_idle(void);
uint8_t app_esb_has_pending_evt(void);

#endif
