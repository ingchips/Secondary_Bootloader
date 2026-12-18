#include "platform_api.h"
#include "port_gen_os_driver.h"
#include "trace.h"
#include "ing_esb_920.h"

#include "rt_pm.h"
#include "rt_mode.h"

#include "board.h"
#include "mode_ble.h"
#include "mode_24g.h"
#include "mode_usb.h"

static trace_rtt_t trace_ctx = {0};

static uint32_t cb_hard_fault(hard_fault_info_t *info, void *_)
{
    (void)_;
    platform_printf("HARDFAULT:\nPC : 0x%08X\nLR : 0x%08X\nPSR: 0x%08X\n"
                    "R0 : 0x%08X\nR1 : 0x%08X\nR2 : 0x%08X\nR3 : 0x%08X\n"
                    "R12: 0x%08X\n",
                    info->pc, info->lr, info->psr,
                    info->r0, info->r1, info->r2, info->r3, info->r12);
    for (;;);
}

static uint32_t cb_assertion(assertion_info_t *info, void *_)
{
    (void)_;
    platform_printf("[ASSERTION] @ %s:%d\n", info->file_name, info->line_no);
    for (;;);
}

static uint32_t cb_heap_out_of_mem(uint32_t tag, void *_)
{
    (void)_;
    platform_printf("[OOM] @ %d\n", tag);
    for (;;);
}

static uint32_t on_lle_init(void *dummy, void *user_data)
{
    (void)dummy;
    (void)user_data;
    return 0;
}

static const platform_evt_cb_table_t evt_cb_table =
{
    .callbacks = {
        [PLATFORM_CB_EVT_HARD_FAULT]             = { .f = (f_platform_evt_cb)cb_hard_fault },
        [PLATFORM_CB_EVT_ASSERTION]              = { .f = (f_platform_evt_cb)cb_assertion },
        [PLATFORM_CB_EVT_HEAP_OOM]               = { .f = (f_platform_evt_cb)cb_heap_out_of_mem },
        [PLATFORM_CB_EVT_PROFILE_INIT]           = { .f = setup_profile },
        [PLATFORM_CB_EVT_LLE_INIT]               = { .f = on_lle_init },
        [PLATFORM_CB_EVT_ON_DEEP_SLEEP_WAKEUP]   = { .f = (f_platform_evt_cb)rt_pm_on_deep_sleep_wakeup },
        [PLATFORM_CB_EVT_QUERY_DEEP_SLEEP_ALLOWED] = { .f = rt_pm_query_deep_sleep_allowed },
        [PLATFORM_CB_EVT_BEFORE_DEEP_SLEEP]      = { .f = rt_pm_before_deep_sleep },
        [PLATFORM_CB_EVT_PUTC]                   = { .f = (f_platform_evt_cb)board_cb_putc },
        [PLATFORM_CB_EVT_TRACE]                  = { .f = (f_platform_evt_cb)cb_trace_rtt, .user_data = &trace_ctx },
        [PLATFORM_CB_EVT_IDLE_PROC]              = { .f = rt_pm_idle_proc },
    }
};

static void on_bt_stack_ready(void)
{
    rt_mode_init();
    mode_ble_register();
    mode_24g_register();
    mode_usb_register();
    rt_mode_start(RT_MODE_24G);
}

uintptr_t app_main(void)
{
    esb_init_dual_mode();

#ifdef PLATFORM_IN_ROM
    platform_rom_hotfix();
    platform_rom_hotfix_using_fpb();
#endif

    platform_set_evt_callback_table(&evt_cb_table);

    board_init();
    rt_pm_init(board_get_pm_ops());
    mode_ble_set_ready_cb(on_bt_stack_ready);

    platform_config(PLATFORM_CFG_ALWAYS_CALL_WAKEUP, PLATFORM_CFG_ENABLE);
    platform_config(PLATFORM_CFG_POWER_SAVING, PLATFORM_CFG_ENABLE);
    platform_config(PLATFORM_CFG_LL_DBG_FLAGS, 0x10);

    trace_rtt_init(&trace_ctx);
    platform_config(PLATFORM_CFG_TRACE_MASK, 0);

    return (uintptr_t)os_impl_get_driver();
}
