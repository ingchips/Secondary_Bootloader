#ifndef _PROFILESTASK_H_
#define _PROFILESTASK_H_

#include <stdint.h>

#ifndef RELEASE_VER
#define RELEASE_VER 0
#endif

/********** LOG **********/
#if (RELEASE_VER == 1)
#define APP_PRINTF  0
#define BSP_PRINTF  0
#define app_printf_hex(p_data, len)
#else
#define APP_PRINTF  1
#define BSP_PRINTF  1
#define app_printf_hex(p_data, len) printf_hexdump(p_data, len)
#endif

#if (APP_PRINTF == 0)
    #define app_printf(...)
#else
    #define app_printf(...) platform_printf(__VA_ARGS__)
#endif

#if (BSP_PRINTF == 0)
    #define log_printf(...)
#else
    #define log_printf(...) platform_printf(__VA_ARGS__)
#endif
/********** LOG **********/


#define APP_RAM_CODE 1

#if (APP_RAM_CODE == 1)
    #define _RAM_CODE_    __attribute__((section(".ram_code")))
#else
    #define _RAM_CODE_
#endif

#define SET_REG_BIT(reg, bit_offset)  *(reg) |= 1 << (bit_offset)

uint32_t setup_profile(void *data, void *user_data);

void noos_set_bare(uint8_t enable);

#endif


