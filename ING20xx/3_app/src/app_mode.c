#include "app_mode.h"
#include "app_esb.h"
#include "app_main.h"
#include "bsp_usb_hid_iap.h"
#include "platform_api.h"
#include "uart_console.h"
#include "profile.h"

static app_mode_e current_mode = APP_MODE_INVALID;
static app_mode_e requested_mode = APP_MODE_USB;
static uint8_t break_loop = 0;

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
		noos_set_bare(1);
	}
	
	break_loop = 1;
    current_mode = requested_mode;
    platform_printf("mode: %s\r\n", current_mode == APP_MODE_USB ? "USB" : "2.4G");
}

void app_mode_init(void)
{
	current_mode = APP_MODE_USB;
	if(current_mode == APP_MODE_USB)
	{
		bsp_usb_init();
		noos_set_bare(1);
	}
	else
	{
		app_esb_start();
		noos_set_bare(1);
	}
}

void app_mode_run(void)
{
	break_loop = 0;
	platform_printf("00000\n");
	if (current_mode == APP_MODE_USB)
	{
		for (;;)
		{
			loop_uart_console();
			app_main_loop();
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
			loop_uart_console();
			app_esb_poll();
			if(break_loop)
			{
				break_loop = 0;
				break;
			}
		}
	}
}
