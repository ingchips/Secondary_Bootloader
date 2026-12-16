#include "bsp_timer.h"
#include "ingsoc.h"
#include "peripheral_timer.h"
#include "platform_api.h"
#include "profile.h"

typedef struct
{
    uint32_t freq;
    uint8_t is_update;
    bsp_timer_irq_callback bsp_timer_cb;
    bsp_timer_update_callback bsp_timer_update_cb;
} bsp_timer_global_t;

// Timer compensation
typedef struct {
    uint32_t reload;
    uint32_t step;
    uint32_t comp_value;
} timer_comp_t;

static bsp_timer_global_t bsp_timer_global = 
{
    .freq = 1000,
    .is_update = 0,
    .bsp_timer_cb = 0,
    .bsp_timer_update_cb = 0,
};

timer_comp_t timer_comp = {0};

// platform_us_timer_handle_t interval_timer_handle;

// static void ing24g_interval_timer_cb(platform_us_timer_handle_t timer_handle, uint64_t time_us, void *param)
// {
//     platform_create_us_timer2(platform_get_us_time() + 1000, ing24g_interval_timer_cb, 0, &interval_timer_handle);
// }
// #include "ing_2p4g_920_rom.h"

// static uint8_t tx_data[8];
_RAM_CODE_ uint32_t timer_isr(void *user_data)
{
    // Register replacement function, clear interrupt
    APB_TMR0->IntStatus = 0xf; // TMR_IntClr(APB_TMR0, 0, 0xf);

    /*  The compensation method for the 32KHz clock frequency TMR
     *
     *  for example 1ms interval: 
     *  reload = 32768 / 1000 = 32.768. However, the hardware timer can only count in integer values (either 32 or 33).
     *  32 tick → 0.9765625 ms; 33 tick → 1.0078125 ms. sometimes 32 tick, sometimes 33 tick, the average is 32.768 ms.
     *  float : 0.768, int : 32768 % 1000 = 768.
     *  Average period ：(32 * 232 + 33 * 768) / 1000 = 32.768.
     * 
     *  Note: APB_TMR0->Reload is value - 1, so 32 -> (32 -1), 33 -> (33 - 1).
     */
    uint32_t reload = timer_comp.reload;
    timer_comp.step += timer_comp.comp_value;
    if (timer_comp.step >= 1000) {
        timer_comp.step -= 1000;
        reload -= 1;
    }

    APB_TMR0->Channels[0].Reload = reload; // TMR_SetReload(APB_TMR0, 0, timer_comp.reload);

    if(bsp_timer_global.bsp_timer_cb)
    {
        bsp_timer_global.bsp_timer_cb();
    }
    // ing2p4g_start_2p4g_tx(4, tx_data);
    return 0;
}

void bsp_timer_init(void)
{
    // enable clk
    SYSCTRL_ClearClkGateMulti(1 << SYSCTRL_ClkGate_APB_TMR0);

    SYSCTRL_SelectTimerClk(TMR_PORT_0, 1, SOURCE_32K_CLK);
    TMR_SetOpMode(APB_TMR0, 0, TMR_CTL_OP_MODE_32BIT_TIMER_x1, TMR_CLK_MODE_EXTERNAL, 0);

    log_printf("TMR_GetClk(APB_TMR0, 0) : %d\n", TMR_GetClk(APB_TMR0, 0));
    platform_set_irq_callback(PLATFORM_CB_IRQ_TIMER0, timer_isr, 0);

    // interval_timer_handle = platform_create_us_timer(platform_get_us_time() + 1000, ing24g_interval_timer_cb, 0);
}

void bsp_timer_uninit(void)
{
    TMR_Enable(APB_TMR0, 0, 0);
    TMR_IntEnable(APB_TMR0, 0, 0);
    __DSB();
    SYSCTRL_SetClkGate(SYSCTRL_ClkGate_APB_TMR0);
}

void bsp_timer_start(uint16_t freq, uint8_t is_update)
{
    uint32_t reload_value = 0;
    bsp_timer_global.freq = freq;
    timer_comp.reload = TMR_GetClk(APB_TMR0, 0) / freq;
    timer_comp.comp_value = 1000 - TMR_GetClk(APB_TMR0, 0) % freq;
    timer_comp.step = 0;

    TMR_Enable(APB_TMR0, 0, 0);
    TMR_IntEnable(APB_TMR0, 0, 0);
    TMR_SetReload(APB_TMR0, 0, timer_comp.reload);
    TMR_Enable(APB_TMR0, 0, 0x01);
    TMR_IntEnable(APB_TMR0, 0, 0x01);
    bsp_timer_global.is_update = is_update;
	log_printf("set reload : %d\n", timer_comp.reload);
}

void bsp_timer_wakeup_resume(void)
{
    timer_comp.reload = TMR_GetClk(APB_TMR0, 0) / bsp_timer_global.freq;
    timer_comp.comp_value = 1000 - TMR_GetClk(APB_TMR0, 0) % bsp_timer_global.freq;
    timer_comp.step = 0;

    TMR_Enable(APB_TMR0, 0, 0);
    TMR_IntEnable(APB_TMR0, 0, 0);
    TMR_SetReload(APB_TMR0, 0, timer_comp.reload);
    TMR_Enable(APB_TMR0, 0, 0x01);
    TMR_IntEnable(APB_TMR0, 0, 0x01);
}

void bsp_timer_update_do(void)
{
    if(bsp_timer_global.is_update)
    {
        bsp_timer_global.is_update = 0;
        if(bsp_timer_global.bsp_timer_update_cb)
        {
            bsp_timer_global.bsp_timer_update_cb(bsp_timer_global.freq);
        }
    }
}

void bsp_timer_callback_register(bsp_timer_irq_callback irq_cb, bsp_timer_update_callback update_cb)
{
    bsp_timer_global.bsp_timer_cb = irq_cb;
    bsp_timer_global.bsp_timer_update_cb = update_cb;
}