/**
 * @file    rt_mode.h
 * @brief   Asynchronous multi-mode dispatcher for BLE, 2.4G, and USB operation.
 *
 * Drives a 3-state transition machine (`IDLE -> EXITING -> ENTERING -> IDLE`) so
 * modes with asynchronous teardown/bring-up (such as BLE disconnect -> stop adv
 * -> disable SM -> wait callbacks, or `btstack_reset()` -> `HCI_RESET` complete)
 * finish cleanly before ownership is handed over to the target mode.
 *
 * While any transition is in progress (`rt_mode_is_switching() != 0`),
 * `RT_PM_LOCK_MODE_SWITCH` stays continuously held to prevent Deep Sleep mid-handoff.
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

/** Asynchronous mode-switch state machine states. */
typedef enum
{
    RT_MODE_SW_IDLE = 0, /**< Steady operation in the current mode. */
    RT_MODE_SW_EXITING,  /**< Current mode is shutting down asynchronously. */
    RT_MODE_SW_ENTERING, /**< Target mode is initializing asynchronously. */
} rt_mode_sw_state_e;

/** Return status for asynchronous mode lifecycle hooks (`begin_*` / `poll_*`). */
typedef enum
{
    RT_MODE_STEP_DONE        =  0, /**< Step completed; state machine may advance. */
    RT_MODE_STEP_IN_PROGRESS =  1, /**< Waiting for async callbacks/events; stay in current state. */
    RT_MODE_STEP_FAILED      = -1, /**< Step failed or timed out; abort/recover transition. */
} rt_mode_step_t;

/**
 * @brief Mode lifecycle and power-policy descriptor registered via `rt_mode_register()`.
 */
typedef struct
{
    /** Optional: initiate entering this mode. Return DONE, IN_PROGRESS, or FAILED. */
    rt_mode_step_t (*begin_enter)(void);
    /** Optional: poll async enter completion while in `RT_MODE_SW_ENTERING`. */
    rt_mode_step_t (*poll_enter)(void);
    /** Optional: initiate leaving this mode. Return DONE, IN_PROGRESS, or FAILED. */
    rt_mode_step_t (*begin_exit)(void);
    /** Optional: poll async exit completion while in `RT_MODE_SW_EXITING`. */
    rt_mode_step_t (*poll_exit)(void);
    /** Bare-metal `while(1)` loop for 2.4G/USB; NULL for BLE (Host-driven). */
    void (*run)(void);
    /** Optional guard checked before starting exit; return 0 to defer while busy (e.g. mid-TX). */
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
 * @brief Request an asynchronous switch to @p target_mode (safe from ISR or main loop).
 *
 * If a switch is already in `EXITING`, updates the queued target so the machine
 * transitions directly to the latest requested mode once exit completes.
 *
 * @param target_mode  Desired mode; ignored if invalid or redundant.
 */
void rt_mode_request(rt_mode_e target_mode);

/**
 * @brief  Check whether a mode switch is pending or actively executing.
 * @return 1 if pending, exiting, or entering; 0 if steady in `RT_MODE_SW_IDLE`.
 */
uint8_t rt_mode_switch_pending(void);

/**
 * @brief  Alias for `rt_mode_switch_pending()` for readability in callbacks/guards.
 * @return 1 while a switch is queued or in progress, 0 otherwise.
 */
uint8_t rt_mode_is_switching(void);

/**
 * @brief  Get the current transition state (`IDLE`, `EXITING`, or `ENTERING`).
 * @return Current `rt_mode_sw_state_e`.
 */
rt_mode_sw_state_e rt_mode_switch_state(void);

/**
 * @brief Advance the asynchronous mode-switch state machine from a safe polling point.
 *
 * Call this periodically from the active mode's main loop (2.4G/USB `while(1)` or
 * BLE `mode_ble_idle()`). Never invoke from inside an HCI/GAP/SM event callback.
 *
 * @return 1 if control must leave the caller's bare-metal loop (active mode changed);
 *         0 if still running in the same mode (including while `EXITING` or `ENTERING`).
 */
uint8_t rt_mode_process_switch(void);

/**
 * @brief  Get the currently active mode.
 * @return Current `rt_mode_e` value.
 */
rt_mode_e rt_mode_current(void);

/**
 * @brief  Get the previously active mode (valid during `begin_enter` / `poll_enter`).
 * @return Previous `rt_mode_e` value (or `RT_MODE_INVALID` on cold start).
 */
rt_mode_e rt_mode_previous(void);

/**
 * @brief  Convert a `rt_mode_e` enum to a human-readable string ("BLE", "2.4G", "USB").
 * @param  mode  Mode enum value.
 * @return Null-terminated constant string.
 */
const char *rt_mode_name(rt_mode_e mode);

#endif
