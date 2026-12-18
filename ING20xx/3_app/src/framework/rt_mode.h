/**
 * @file    rt_mode.h
 * @brief   Lightweight multi-mode dispatcher for BLE, 2.4G, and USB operation.
 *
 * Decouples mode transitions from mode-specific business logic: each mode
 * registers a `rt_mode_ops_t` descriptor (`enter`, `exit`, `run`, `can_switch_out`,
 * `query_deep_sleep`). Switching is requested asynchronously via `rt_mode_request()`
 * and applied safely at the current mode's polling point via `rt_mode_process_switch()`.
 *
 * Typical usage:
 * @code
 *   // 1. Register modes at boot (after HCI_STATE_WORKING):
 *   rt_mode_init();
 *   mode_ble_register();
 *   mode_24g_register();
 *   mode_usb_register();
 *   rt_mode_start(RT_MODE_24G);
 *
 *   // 2. Request switch from key scan / switch / UART command:
 *   rt_mode_request(RT_MODE_USB);
 *
 *   // 3. Apply switch inside bare-metal loop:
 *   if (rt_mode_process_switch())
 *       break;
 * @endcode
 */
#ifndef RT_MODE_H
#define RT_MODE_H

#include <stdint.h>

/** Supported operating modes. */
typedef enum
{
    RT_MODE_INVALID = 0, /**< Uninitialized state before `rt_mode_start()`. */
    RT_MODE_BLE,         /**< BLE mode driven by Platform/Host event loop. */
    RT_MODE_24G,         /**< 2.4G ESB mode driven by bare-metal `while(1)` loop. */
    RT_MODE_USB,         /**< USB HID mode driven by bare-metal `while(1)` loop. */
    RT_MODE_MAX,
} rt_mode_e;

/**
 * @brief Mode lifecycle and power-policy descriptor registered via `rt_mode_register()`.
 */
typedef struct
{
    /** Optional hook invoked when entering this mode (init hardware/locks). */
    void (*enter)(void);
    /** Optional hook invoked when leaving this mode (stop timers/RF/USB, release locks). */
    void (*exit)(void);
    /** Bare-metal `while(1)` loop for 2.4G/USB; set to NULL for BLE (uses Host loop). */
    void (*run)(void);
    /** Optional guard checked before leaving mode; return 0 to defer switch while busy (e.g. mid-TX). */
    uint8_t (*can_switch_out)(void);
    /** Optional Deep Sleep permission callback returning `PLATFORM_ALLOW_*` flags or 0. */
    uint32_t (*query_deep_sleep)(void);
} rt_mode_ops_t;

/**
 * @brief Initialize the mode framework and bind its Deep Sleep query hook into `rt_pm`.
 */
void rt_mode_init(void);

/**
 * @brief Register a mode descriptor.
 * @param mode  Target mode enum (`RT_MODE_BLE`, `RT_MODE_24G`, or `RT_MODE_USB`).
 * @param ops   Pointer to static `rt_mode_ops_t` descriptor (must remain valid).
 */
void rt_mode_register(rt_mode_e mode, const rt_mode_ops_t *ops);

/**
 * @brief Enter the initial mode after all modes have been registered.
 * @param initial_mode  First active mode (e.g. `RT_MODE_24G`).
 */
void rt_mode_start(rt_mode_e initial_mode);

/**
 * @brief Request an asynchronous switch to @p target_mode (safe to call from ISR or task).
 *
 * The actual transition happens when the active mode calls `rt_mode_process_switch()`.
 *
 * @param target_mode  Desired mode; ignored if invalid or already active.
 */
void rt_mode_request(rt_mode_e target_mode);

/**
 * @brief  Check whether a mode switch to a different mode is pending.
 * @return 1 if a switch is pending, 0 otherwise.
 */
uint8_t rt_mode_switch_pending(void);

/**
 * @brief Execute a pending mode switch if the current mode allows leaving.
 *
 * Acquires `RT_PM_LOCK_MODE_SWITCH`, calls `old->exit()`, updates the active mode,
 * calls `new->enter()`, updates `rt_noos_set_bare_entry(new->run)`, and releases the lock.
 *
 * @return 1 if the switch completed (bare-metal caller MUST break out of its loop);
 *         0 if no switch was pending or `can_switch_out()` returned 0.
 */
uint8_t rt_mode_process_switch(void);

/**
 * @brief  Get the currently active mode.
 * @return Current `rt_mode_e` value.
 */
rt_mode_e rt_mode_current(void);

/**
 * @brief  Convert a `rt_mode_e` enum to a human-readable string ("BLE", "2.4G", "USB").
 * @param  mode  Mode enum value.
 * @return Null-terminated constant string.
 */
const char *rt_mode_name(rt_mode_e mode);

#endif
