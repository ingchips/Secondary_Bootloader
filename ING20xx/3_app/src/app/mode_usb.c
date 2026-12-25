#include "mode_usb.h"
#include "rt_mode.h"
#include "rt_pm.h"
#include "app_main.h"
#include "bsp_usb_hid_iap.h"
#include "uart_console.h"
#include "platform_api.h"

#define USB_SUSPEND_WFI_DELAY_US 2000000u

static volatile uint8_t s_usb_suspended = 0;
static volatile uint64_t s_usb_suspend_since_us = 0;
static volatile uint8_t s_usb_enable_lowpower = 0;

static void usb_event_cb(uint8_t event)
{
    switch (event)
    {
    case USB_EVT_SUSPEND:
        if (!s_usb_suspended)
        {
            s_usb_enable_lowpower = 0;
            s_usb_suspend_since_us = platform_get_us_time();
            s_usb_suspended = 1;
        }
        break;
    case USB_EVT_RESUME:
    case USB_EVT_RESET:
    case USB_EVT_SET_ADDRESS:
    case USB_EVT_ENUM_SUCCESS:
    case USB_EVT_TX_DONE:
    case USB_EVT_TX_CONTINUE:
    case USB_EVT_ENABLED:
    case USB_EVT_DISABLED:
        s_usb_enable_lowpower = 0;
        s_usb_suspended = 0;
        break;
    default:
        break;
    }
}

static uint8_t mode_usb_can_wfi(void)
{
    return (s_usb_suspended && s_usb_enable_lowpower) ? 1u : 0u;
}

static rt_mode_step_t mode_usb_begin_enter(void)
{
    s_usb_enable_lowpower = 0;
    s_usb_suspended = 0;
    bsp_usb_init();
    return RT_MODE_STEP_DONE;
}

static rt_mode_step_t mode_usb_begin_exit(void)
{
    bsp_usb_disable();
    platform_set_irq_callback(PLATFORM_CB_IRQ_USB, NULL, NULL);
    CtlReport_Claer_Func();
    SendBusy_Claer_Func();
#ifdef FEATURE_DISCONN_DETECT
    platform_set_timer(bsp_usb_device_disconn_timeout, 0);
#endif
    s_usb_enable_lowpower = 0;
    s_usb_suspended = 0;
    return RT_MODE_STEP_DONE;
}

static void mode_usb_run(void)
{
    while (rt_mode_current() == RT_MODE_USB)
    {
        loop_uart_console();
        app_main_loop();

        if (rt_mode_process_switch())
        {
            break;
        }

        if (s_usb_suspended)
        {
            if (!s_usb_enable_lowpower &&
                (platform_get_us_time() - s_usb_suspend_since_us >= USB_SUSPEND_WFI_DELAY_US))
            {
                s_usb_enable_lowpower = 1;
            }
            if (s_usb_enable_lowpower)
            {
                rt_pm_wfi_usb(mode_usb_can_wfi);
            }
        }
    }
}

static const rt_mode_ops_t s_mode_usb_ops = {
    .begin_enter      = mode_usb_begin_enter,
    .poll_enter       = NULL,
    .begin_exit       = mode_usb_begin_exit,
    .poll_exit        = NULL,
    .run              = mode_usb_run,
    .can_switch_out   = NULL,
    .query_deep_sleep = NULL,
};

void mode_usb_register(void)
{
    bsp_usb_evt_handler_register(usb_event_cb);
    rt_mode_register(RT_MODE_USB, &s_mode_usb_ops);
}
