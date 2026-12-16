#ifndef APP_ESB__H
#define APP_ESB__H

#include "ing_esb_920.h"

ingesb_status_t app_esb_start(void);
void app_esb_stop(void);
void app_esb_poll(void);

#endif
