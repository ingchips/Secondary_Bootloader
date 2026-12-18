/**
 * @file    profile.h
 * @brief   Thin compatibility header preserving vendor `app_main.c`, `bsp/`, and `IAP/` includes.
 *
 * Re-exports common macros from `rt_common.h` and `setup_profile()` so legacy files
 * compile without modification. New code should include `rt_common.h` or `mode_ble.h` directly.
 */
#ifndef _PROFILESTASK_H_
#define _PROFILESTASK_H_

#include "rt_common.h"

uint32_t setup_profile(void *data, void *user_data);

#endif
