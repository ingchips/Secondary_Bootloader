#include <stdio.h>
#include <string.h>
#include "profile.h"
#include "ingsoc.h"
#include "platform_api.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "queue.h"
#include "trace.h"

static uint32_t cb_hard_fault(hard_fault_info_t *info, void *_)
{
    platform_printf("HARDFAULT:\nPC : 0x%08X\nLR : 0x%08X\nPSR: 0x%08X\n"
                    "R0 : 0x%08X\nR1 : 0x%08X\nR2 : 0x%08X\nR3 : 0x%08X\n"
                    "R12: 0x%08X\n",
                    info->pc, info->lr, info->psr,
                    info->r0, info->r1, info->r2, info->r3, info->r12);
    for (;;);
}

static uint32_t cb_assertion(assertion_info_t *info, void *_)
{
    platform_printf("[ASSERTION] @ %s:%d\n",
                    info->file_name,
                    info->line_no);
    for (;;);
}

static uint32_t cb_heap_out_of_mem(uint32_t tag, void *_)
{
    platform_printf("[OOM] @ %d\n", tag);
    for (;;);
}

#define PRINT_PORT    APB_UART0

uint32_t cb_putc(char *c, void *dummy)
{
    while (apUART_Check_TXFIFO_FULL(PRINT_PORT) == 1);
    UART_SendData(PRINT_PORT, (uint8_t)*c);
    return 0;
}

int fputc(int ch, FILE *f)
{
    cb_putc((char *)&ch, NULL);
    return ch;
}

void config_uart(uint32_t freq, uint32_t baud)
{
    UART_sStateStruct config;

    config.word_length       = UART_WLEN_8_BITS;
    config.parity            = UART_PARITY_NOT_CHECK;
    config.fifo_enable       = 1;
    config.two_stop_bits     = 0;
    config.receive_en        = 1;
    config.transmit_en       = 1;
    config.UART_en           = 1;
    config.cts_en            = 0;
    config.rts_en            = 0;
    config.rxfifo_waterlevel = 1;
    config.txfifo_waterlevel = 1;
    config.ClockFrequency    = freq;
    config.BaudRate          = baud;

    apUART_Initialize(PRINT_PORT, &config, 0);
}

void setup_peripherals(void)
{
    config_uart(OSC_CLK_FREQ, 115200);
}

uint32_t on_lle_init(void *dummy, void *user_data)
{
    (void)(dummy);
    (void)(user_data);
    return 0;
}

uint32_t on_deep_sleep_wakeup(void *dummy, void *user_data)
{
    (void)(dummy);
    (void)(user_data);
    setup_peripherals();
    return 0;
}

uint32_t query_deep_sleep_allowed(void *dummy, void *user_data)
{
    (void)(dummy);
    (void)(user_data);
    // TODO: return 0 if deep sleep is not allowed now; else deep sleep is allowed
    return 0;
}

trace_rtt_t trace_ctx = {0};


static const platform_evt_cb_table_t evt_cb_table =
{
    .callbacks = {
        [PLATFORM_CB_EVT_HARD_FAULT] = {
            .f = (f_platform_evt_cb)cb_hard_fault,
        },
        [PLATFORM_CB_EVT_ASSERTION] = {
            .f = (f_platform_evt_cb)cb_assertion,
        },
        [PLATFORM_CB_EVT_HEAP_OOM] = {
            .f = (f_platform_evt_cb)cb_heap_out_of_mem,
        },
        [PLATFORM_CB_EVT_PROFILE_INIT] = {
            .f = setup_profile,
        },
        [PLATFORM_CB_EVT_LLE_INIT] = {
            .f = on_lle_init,
        },
        [PLATFORM_CB_EVT_ON_DEEP_SLEEP_WAKEUP] = {
            .f = (f_platform_evt_cb)on_deep_sleep_wakeup,
        },
        [PLATFORM_CB_EVT_QUERY_DEEP_SLEEP_ALLOWED] = {
            .f = query_deep_sleep_allowed,
        },
        [PLATFORM_CB_EVT_PUTC] = {
            .f = (f_platform_evt_cb)cb_putc,
        },
        [PLATFORM_CB_EVT_TRACE] = {
            .f = (f_platform_evt_cb)cb_trace_rtt,
            .user_data = &trace_ctx,
        },
    }
};

#define DEF_FLAG 0x5A5A5A5A

/**** 跳转普通二级 boot 示例函数 ****/
// interface: 1_secondary_bootloader_usb\src\IAP\IAP_Bootloader.c
//typedef struct block_info
//{
//    uint32_t size;
//    uint32_t dst;
//    uint32_t src;
//    uint32_t magic;
//} block_info_t;

//int program_fota_metadata(const int block_num, const fota_update_block_t *blocks)
//{
//#define START               (FLASH_BASE + EFLASH_ERASABLE_SIZE)

//	int i;
//	block_info_t info =
//	{
//		.magic = DEF_FLAG,
//	};

//	erase_flash_sector(START);

//	uint32_t addr = START + EFLASH_ERASABLE_SIZE - sizeof(info);

//	for (i = 0; i < block_num; i++, addr -= sizeof(info))
//	{
//		info.size = blocks[i].size;
//		info.dst  = blocks[i].dest;
//		info.src  = blocks[i].src;
//		int r = write_flash(addr, (uint8_t *)&info, sizeof(info));
//		if (r) return r;
//	}

//	return 0;
//}

//void jump_second_boot()
//{
//    fota_update_block_t ota_meta;
//	// 分别填写升级固件源地址、目标地址、大小
////     ota_meta.src = ;
////     ota_meta.dest = ;
////     ota_meta.size = ;
//    program_fota_metadata(1, &ota_meta);
//    
//     /* reset */
//	SYSCTRL_Reset();
//}
/**** 跳转普通二级 boot 示例函数 ****/


/**** 跳转带 USB 升级功能的二级 boot 示例函数 ****/
#include "IAP.h"

static SemaphoreHandle_t jump_boot_sem = NULL; // this is realtime task..
void jump_boot_task_give_sem(void)
{	
	// realtime task start...
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
	if(jump_boot_sem)
	{
		BaseType_t xIsInInterrupt = IS_IN_INTERRUPT();

		if (xIsInInterrupt == pdTRUE)
		{
			xSemaphoreGiveFromISR(jump_boot_sem, &xHigherPriorityTaskWoken);
			portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
		}
		else
		{
			xSemaphoreGive(jump_boot_sem);	
		}
	}
}

void jump_boot_task(void *pvParameters)
{
	while(1)
	{
		BaseType_t r = xSemaphoreTake(jump_boot_sem, portMAX_DELAY);
		if (pdTRUE != r) continue;
		if(set_enter_second_boot() == 0)
		{
			SYSCTRL_Reset();
		}
		else
		{
			platform_printf("Set enter second boot error!\n");
		}
	}
}
/**** 跳转带 USB 升级功能的二级 boot 示例函数 ****/

uintptr_t app_main()
{
#ifdef PLATFORM_IN_ROM
    platform_rom_hotfix();
#endif

    SYSCTRL_Init();
    // setup event handlers
    platform_set_evt_callback_table(&evt_cb_table);

    setup_peripherals();
	
	IAP_Init();

    trace_rtt_init(&trace_ctx);
	
    xTaskCreate(jump_boot_task, "jump", 512, NULL,               
                 tskIDLE_PRIORITY+1, NULL);
	
	jump_boot_sem = xSemaphoreCreateBinary();
    return 0;
}

