#include <stdio.h>
#include <string.h>
#include "profile.h"
#include "ingsoc.h"
#include "platform_api.h"
#include "FreeRTOS.h"
#include "task.h"
#include "trace.h"
#include "app_main.h"
#include "ing_esb_920.h"
#include "uart_console.h"
#include "app_esb.h"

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

uint32_t uart_isr(void *user_data)
{
    uint32_t status;

    while(1)
    {
        status = apUART_Get_all_raw_int_stat(APB_UART0);
        if (status == 0)
            break;

        APB_UART0->IntClear = status;

        while (apUART_Check_RXFIFO_EMPTY(APB_UART0) != 1)
        {
            char c = APB_UART0->DataRead;
            console_rx_data(&c, 1);
//            log_printf("%c ", c);
        }
    }
    return 0;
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

    apUART_Initialize(PRINT_PORT, &config, (1 << bsUART_RECEIVE_INTENAB) | (1 << bsUART_TIMEOUT_INTENAB));
    platform_set_irq_callback(PLATFORM_CB_IRQ_UART0, uart_isr, NULL);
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
	
	platform_printf("wakeup\n");
    return 0;
}

_RAM_CODE_ uint32_t query_deep_sleep_allowed(void *dummy, void *user_data)
{
//    if(mode_obs.current_mode == APP_MODE_USB) // USB 模式下的二级休眠是降频进入 WFI
//    {
//        return 0;
//    }

//    if(!app_low_power_enable()) // 其余模式没有使能休眠也是降频进入 WFI
//    {
//        return 0;
//    }

    /*在 COM_SLEEP 的状态下每100ms会唤醒一次键盘，然后发送一笔数据，当检测到2.4G将这一包数据发送完成之后，则会再次进入休眠*/
    if(app_24g_is_idle() == 0) //当有任务忙的时候，系统不会进入睡眠状态；
    {
        return 0;
    }

	app_sys_sleep_prepare();
	
	platform_printf("sleep\n");

    // 等待串口fifo数据发送完成后才会休眠
    while (apUART_Check_TXFIFO_EMPTY(PRINT_PORT) == 0);
    while (apUART_Check_BUSY(PRINT_PORT) == 1);

    GIO_EnableRetentionGroupB(1);						//锁存IO
    GIO_EnableRetentionGroupA(1);

    // TODO: 如果现在不允许深度睡眠则返回 0，进入 IDLE; 否则允许深度睡眠
    return PLATFORM_ALLOW_DEEP_SLEEP | PLATFORM_ALLOW_BLE_ONLY_SLEEP;
}

trace_rtt_t trace_ctx = {0};


_RAM_CODE_ uint32_t idle_proc(void *dummy, void *user_data)
{	
    const uint32_t reg = AON1_CTRL_BASE + 0x28;
	uint32_t t;

	// 无线模式下的降频
	// SYSCTRL_ConfigPLLClk(5, 80, 63);                // PLL output = 6.095MHz
	t = io_read(reg);
	t &= ~(0xfffffeul);
	t |= (5 << 1) | (80 << 7) | (63 << 15) | (6 << 21);
	io_write(reg, t);

	// USB 模式下的降频
	// SYSCTRL_SelectHClk(SYSCTRL_CLK_PLL_DIV_15);
	// SYSCTRL_SelectFlashClk(SYSCTRL_CLK_PLL_DIV_15);

	__DSB();
	__WFI(); // 除非有中断事件，不然不会退出
	__ISB();


	// 无线模式下恢复频率
	// SYSCTRL_ConfigPLLClk(5, 80, 1);                // PLL output = 384MHz
	t = io_read(reg);
	t &= ~(0xfffffeul);
	t |= (5 << 1) | (80 << 7) | (1 << 15) | (6 << 21);
	io_write(reg, t);

	// USB 模式恢复频率
	// SYSCTRL_SelectFlashClk(SYSCTRL_CLK_PLL_DIV_5);
	// SYSCTRL_SelectHClk(SYSCTRL_CLK_PLL_DIV_3);

    return 0;
}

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
        [PLATFORM_CB_EVT_IDLE_PROC] = {
            .f = idle_proc,
        },
    }
};

static void setup_pll_clk_and_sleep_para(void)
{
#define TIME_REDUCTION 3800
#define LL_DELAY       2000
#define LATENCY_PRE    12
	//量产版芯片的 Flash 电压和工作频率的关系
	//如果芯片供电电压小于2.7V，颗粒频率最高40M（这时Cube显示的Flash最高频率80MHz，因为颗粒频率为Cube显示的Flash频率的一半）；
	//如果芯片供电电压高于或等于2.7V，颗粒频率最高104MHz（这时Cube显示的Flash最高频率208MHz）
	//需要根据不同的供电电源类型采取合适的方案，避免Flash颗粒频率超频引起死机问题。

	//设置主频
    SYSCTRL_SelectFlashClk(SYSCTRL_CLK_SLOW);
    SYSCTRL_SelectHClk(SYSCTRL_CLK_SLOW);
    SYSCTRL_ConfigPLLClk(5, 80, 1);    // PLL 384Mhz
	#if 1
    SYSCTRL_SelectFlashClk(SYSCTRL_CLK_PLL_DIV_5);  // 76.80Mhz   
	#else
	SYSCTRL_SelectFlashClk(SYSCTRL_CLK_PLL_DIV_2);  // 192.00Mhz
	#endif
	
    SYSCTRL_SelectHClk(SYSCTRL_CLK_PLL_DIV_3); // 128MHz
   
    platform_config(PLATFORM_CFG_DEEP_SLEEP_TIME_REDUCTION, TIME_REDUCTION);
    platform_config(PLATFORM_CFG_LL_DELAY_COMPENSATION, LL_DELAY);
    ll_config(LL_CFG_SLAVE_LATENCY_PRE_WAKE_UP, LATENCY_PRE);

    platform_config(PLATFORM_CFG_32K_CLK_ACC, 1000);
}

uintptr_t app_main()
{
    esb_init_dual_mode();
	
#ifdef PLATFORM_IN_ROM
    platform_rom_hotfix();
    platform_rom_hotfix_using_fpb();
#endif

    SYSCTRL_Init();
    GIO_EnableRetentionGroupA(0);
    GIO_EnableRetentionGroupB(0);
	
    // setup event handlers
    platform_set_evt_callback_table(&evt_cb_table);
	
	SYSCTRL_ConfigBOR(SYSCTRL_PDR_1V35, 1, 1);

    setup_pll_clk_and_sleep_para();

 	SYSCTRL_EnableDCDCMode(1);

    setup_peripherals();
	
	app_power_on_init();

    platform_config(PLATFORM_CFG_POWER_SAVING, PLATFORM_CFG_ENABLE);
    platform_config(PLATFORM_CFG_LL_DBG_FLAGS, 0x10);

    trace_rtt_init(&trace_ctx);
    // TODO: config trace mask
    platform_config(PLATFORM_CFG_TRACE_MASK, 0);
	
	return (uintptr_t)os_impl_get_driver();
}

