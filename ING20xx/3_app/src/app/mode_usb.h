/**
 * @file    mode_usb.h
 * @brief   USB HID bare-metal `while(1)` mode module.
 *
 * Registers `RT_MODE_USB` with `rt_mode` and subscribes to `bsp_usb_hid_iap` bus events.
 * Holds `RT_PM_LOCK_USB` while active (inhibiting Deep Sleep) and enters USB-safe
 * 48 MHz-preserving low-frequency WFI (`rt_pm_wfi_usb`) after 2 s of continuous USB Suspend.
 *
 * Customer USB HID report logic should be added inside `mode_usb_run()` in `mode_usb.c`.
 */
#ifndef MODE_USB_H
#define MODE_USB_H

/**
 * @brief Register USB bus event handler and the `RT_MODE_USB` descriptor with `rt_mode`.
 */
void mode_usb_register(void);

#endif
