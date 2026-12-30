#include <stdio.h>
#include "board.h"
#include "rt_common.h"
#include "ingsoc.h"
#include "platform_api.h"
#include "app_main.h"
#include "uart_console.h"

#define PRINT_PORT      APB_UART0
#define TIME_REDUCTION  3800
#define LL_DELAY        2000
#define LATENCY_PRE     12

uint32_t board_cb_putc(char *c, void *dummy)
{
    (void)dummy;
    while (apUART_Check_TXFIFO_FULL(PRINT_PORT) == 1);
    UART_SendData(PRINT_PORT, (uint8_t)*c);
    return 0;
}

int fputc(int ch, FILE *f)
{
    (void)f;
    board_cb_putc((char *)&ch, NULL);
    return ch;
}

static uint32_t uart_isr(void *user_data)
{
    uint32_t status;
    (void)user_data;

    while (1)
    {
        status = apUART_Get_all_raw_int_stat(PRINT_PORT);
        if (status == 0)
            break;

        PRINT_PORT->IntClear = status;

        while (apUART_Check_RXFIFO_EMPTY(PRINT_PORT) != 1)
        {
            char c = PRINT_PORT->DataRead;
            console_rx_data(&c, 1);
        }
    }
    return 0;
}

static void config_uart(uint32_t freq, uint32_t baud)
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

/* AAPCS 通过 R0 传入 us。裸函数只写基本汇编，避免编译器生成栈访问，手动用 BX LR 返回。 */
_RAM_CODE_ __attribute__((naked, noinline))
void gm_delay_x1us(uint32_t us)
{
    /* SUBS/BNE 总循环次数 = us × 校准系数。请根据实测延时调整 #20，并更新 board.h 中的参数上限。 */
    __asm volatile(
        "movs r1, #20       \n"
        "muls r0, r1        \n"
        "cbz  r0, 2f        \n"
        "1:                 \n"
        "subs r0, r0, #1    \n"
        "bne  1b            \n"
        "2:                 \n"
        "bx   lr            \n"
    );
}

void setup_peripherals(void)
{
    config_uart(OSC_CLK_FREQ, 115200);
}

static void setup_pll_and_sleep_params(void)
{
    /* Flash clk <= 80MHz when VDD < 2.7V (76.8MHz via PLL/5); HCLK = 128MHz via PLL/3. */
    SYSCTRL_SelectFlashClk(SYSCTRL_CLK_SLOW);
    SYSCTRL_SelectHClk(SYSCTRL_CLK_SLOW);
    SYSCTRL_ConfigPLLClk(5, 80, 1);
    SYSCTRL_SelectFlashClk(SYSCTRL_CLK_PLL_DIV_5);
    SYSCTRL_SelectHClk(SYSCTRL_CLK_PLL_DIV_3);

    platform_config(PLATFORM_CFG_DEEP_SLEEP_TIME_REDUCTION, TIME_REDUCTION);
    platform_config(PLATFORM_CFG_LL_DELAY_COMPENSATION, LL_DELAY);
    ll_config(LL_CFG_SLAVE_LATENCY_PRE_WAKE_UP, LATENCY_PRE);
    platform_config(PLATFORM_CFG_32K_CLK_ACC, 1000);
}

void board_init(void)
{
    SYSCTRL_Init();
    GIO_EnableRetentionGroupA(0);
    GIO_EnableRetentionGroupB(0);
    SYSCTRL_ConfigBOR(SYSCTRL_PDR_1V35, 1, 1);

    setup_pll_and_sleep_params();
    SYSCTRL_EnableDCDCMode(1);

    setup_peripherals();
    app_power_on_init();
}

_RAM_CODE_ static void board_before_sleep(void)
{
    app_sys_sleep_prepare();
    /* Wait for UART0 TX FIFO/shifter to finish draining before IO retention latches. */
    while (apUART_Check_TXFIFO_EMPTY(PRINT_PORT) == 0);
    while (apUART_Check_BUSY(PRINT_PORT) != 0);
}

static void board_after_wakeup(uint8_t reason)
{
    setup_peripherals();
    app_sys_wakeup_callback(reason);
}

static const rt_pm_board_ops_t s_board_pm_ops = {
    .before_sleep = board_before_sleep,
    .after_wakeup = board_after_wakeup,
};

const rt_pm_board_ops_t *board_get_pm_ops(void)
{
    return &s_board_pm_ops;
}
