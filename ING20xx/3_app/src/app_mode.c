#include "app_mode.h"
#include "app_esb.h"
#include "app_main.h"
#include "bsp_usb_hid_iap.h"
#include "platform_api.h"
#include "uart_console.h"

#define USB_SUSPEND_WFI_DELAY_US 2000000u

static app_mode_e current_mode = APP_MODE_INVALID;
static app_mode_e requested_mode = APP_MODE_USB;
static uint8_t break_loop = 0;
static volatile uint8_t usb_suspended;
static volatile uint64_t usb_suspend_since_us;

static uint8_t is_lowpower = 0;

static void app_mode_usb_event(uint8_t event)
{
    switch (event)
    {
    case USB_EVT_SUSPEND:
        if (!usb_suspended)
        {
            usb_suspend_since_us = platform_get_us_time();
            usb_suspended = 1;
        }
        break;
    case USB_EVT_RESUME:
    case USB_EVT_RESET:
    case USB_EVT_SET_ADDRESS:
    case USB_EVT_ENABLED:
    case USB_EVT_DISABLED:
        usb_suspended = 0;
        break;
    default:
        break;
    }
}

_RAM_CODE_ static void usb_suspend_wfi(void)
{
    if (!usb_suspended)
        return;

    if (usb_suspended && platform_get_us_time() - usb_suspend_since_us >= USB_SUSPEND_WFI_DELAY_US)
    {
        SYSCTRL_SelectHClk(SYSCTRL_CLK_PLL_DIV_15);
        SYSCTRL_SelectFlashClk(SYSCTRL_CLK_PLL_DIV_15);
        __DSB();
        __WFI();
        __ISB();
        SYSCTRL_SelectFlashClk(SYSCTRL_CLK_PLL_DIV_5);
        SYSCTRL_SelectHClk(SYSCTRL_CLK_PLL_DIV_3);
    }
}

_RAM_CODE_ static void esb_wfi(void)
{
    const uint32_t reg = AON1_CTRL_BASE + 0x28;
	uint32_t t;
	// 无线模式下的降频
	// SYSCTRL_ConfigPLLClk(5, 80, 63);                // PLL output = 6.095MHz
	t = io_read(reg);
	t &= ~(0xfffffeul);
	t |= (5 << 1) | (80 << 7) | (63 << 15) | (6 << 21);
	io_write(reg, t);
	
	__DSB();
	__WFI();
	__ISB();
	
	// 无线模式下恢复频率
	// SYSCTRL_ConfigPLLClk(5, 80, 1);                // PLL output = 384MHz
	t = io_read(reg);
	t &= ~(0xfffffeul);
	t |= (5 << 1) | (80 << 7) | (1 << 15) | (6 << 21);
	io_write(reg, t);
}

app_mode_e app_mode_get(void)
{
    return current_mode;
}

void app_mode_switch(app_mode_e mode)
{
    if (current_mode == mode)
        return;
	
    if (current_mode == APP_MODE_USB)
        bsp_usb_disable();
    else if (current_mode == APP_MODE_24G)
        app_esb_stop();
	
	
	requested_mode = mode;
	
    if (requested_mode == APP_MODE_24G)
    {
        platform_printf("2.4G start : %d\r\n", app_esb_start());
		noos_set_bare(1);
    }
    else if (requested_mode == APP_MODE_USB)
	{
        bsp_usb_init();
		usb_suspended = 1;
		noos_set_bare(1);
	}
	
	break_loop = 1;
    current_mode = requested_mode;
    platform_printf("mode: %s\r\n", current_mode == APP_MODE_USB ? "USB" : "2.4G");
}

void app_mode_init(void)
{
    bsp_usb_evt_handler_register(app_mode_usb_event);
	current_mode = APP_MODE_24G;
	if(current_mode == APP_MODE_USB)
	{
		bsp_usb_init();
		usb_suspended = 1;
		noos_set_bare(1);
	}
	else
	{
		app_esb_start();
		noos_set_bare(1);
	}
}

static uint8_t deepsleep_to_send_flag = 0;
static void radio_deepsleep_send()
{
	platform_printf("timer\n");
	deepsleep_to_send_flag = 1;
	platform_set_timer(radio_deepsleep_send, 500000 / 625);
}

void app_lowpower_enable(void)
{
	platform_printf("enable lowpoer_enable\n");
	is_lowpower = 1;
	platform_set_timer(radio_deepsleep_send, 500000 / 625);
}

uint8_t app_is_lowpower()
{
	return is_lowpower;
}

void app_mode_run(void)
{
	break_loop = 0;
	if (current_mode == APP_MODE_USB)
	{
		for (;;)
		{
			loop_uart_console();
			app_main_loop();
            usb_suspend_wfi();
			if(break_loop)
			{
				break_loop = 0;
				break;
			}
		}
	}
	else 
	{
		for (;;)
		{
			if(deepsleep_to_send_flag == 1)
			{
				ingesb_work_state_t state;
				deepsleep_to_send_flag = 0;
                ingesb_get_state(&state);
                if (state == INGESB_STATE_IDLE)
                {
                    ingesb_lle_init_patch();          // 初始化无线硬件通道
                    app_esb_send_test();
					platform_printf("send data\n");
                }
				
			}
			loop_uart_console();
			app_esb_poll();
			if(break_loop)
			{
				break_loop = 0;
				break;
			}
			if(is_lowpower)
			{
				break;
			}
			else
			{
				esb_wfi();
			}
		}
	}
}
