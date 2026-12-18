/**
 * @file    rt_common.h
 * @brief   Common macros shared by framework, BSP, and application modules.
 *
 * Provides logging wrappers, RAM-code placement attributes, and register bit
 * helpers so upper/lower layers do not depend on BLE profile headers.
 */
#ifndef RT_COMMON_H
#define RT_COMMON_H

#include <stdint.h>

/** Set to 1 to disable debug logs in release builds. */
#ifndef RELEASE_VER
#define RELEASE_VER 0
#endif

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

/** Place latency-critical or sleep-path functions in SRAM (.ram_code). */
#define APP_RAM_CODE 1

#if (APP_RAM_CODE == 1)
#define _RAM_CODE_  __attribute__((section(".ram_code")))
#else
#define _RAM_CODE_
#endif

/** Set a single bit at @p bit_offset in a memory-mapped register @p reg. */
#define SET_REG_BIT(reg, bit_offset) (*(reg) |= (1u << (bit_offset)))

#endif
