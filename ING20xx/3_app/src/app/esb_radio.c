#include "esb_radio.h"
#include "rt_common.h"
#include "rt_pm.h"
#include "ingsoc.h"
#include "platform_api.h"

static INGESB_Config_t s_config = {
    .Mode = MODE_PTX,
    .PHY = ESB_PHY_2M,
    .Channel = 2443,
    .AddrLen = 4,
    .CrcMode = 2,
    .PidMode = 1,
    .RetransDelay = 200,
    .TXPOW = 63,
    .TimeOut = 1600,
    .TimeOutMode = 1,
    .base_addr_0 = {0xB3, 0xB3, 0xB3, 0x00},
    .base_addr_1 = {0xC2, 0xC2, 0xC2, 0x00},
    .addr_prefix = {0xB3, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, 0xC8},
};

static const ing_esb_payload_t s_test_packet = {
    .pipe = 0,
    .DataLen = 2,
    .noack = 1,
    .Data = {0x01, 0xFE},
};

static volatile uint8_t s_tx_done = 0;
static uint8_t s_initialized = 0;

static void esb_event_cb(void)
{
    s_tx_done = 1;
}

static void finish_tx(void)
{
    s_tx_done = 0;
    rt_pm_unlock(RT_PM_LOCK_RADIO_TX);
}

ingesb_status_t esb_radio_start(void)
{
    ingesb_status_t status;
    if (!s_initialized)
    {
        ingesb_set_irq_callback(INGESB_CB_EVENT, esb_event_cb);
        status = ingesb_switch_to_ESB(&s_config);
        if (status != INGESB_SUCCESS)
            return status;

        ingesb_set_address_enable();
        s_initialized = 1;
    }

    s_tx_done = 0;
    rt_pm_lock(RT_PM_LOCK_RADIO_TX);
    status = ingesb_start_tx(s_test_packet);
    if (status != INGESB_SUCCESS)
    {
        finish_tx();
        esb_radio_stop();
    }
    return status;
}

void esb_radio_stop(void)
{
    if (s_initialized)
    {
        ingesb_switch_to_BLE();
        s_initialized = 0;
    }
    finish_tx();
}

void esb_radio_send_test(void)
{
    s_tx_done = 0;
    rt_pm_lock(RT_PM_LOCK_RADIO_TX);
    if (ingesb_start_tx(s_test_packet) != INGESB_SUCCESS)
    {
        finish_tx();
    }
}

void esb_radio_poll(void)
{
    if (s_tx_done)
    {
        finish_tx();
        platform_printf("2.4G TX complete\r\n");
    }
}

uint8_t esb_radio_is_idle(void)
{
    if (ing_ble_esb_state_get() == MODE_ESB)
    {
        ingesb_work_state_t state = INGESB_STATE_IDLE;
        ingesb_get_state(&state);
        return (state == INGESB_STATE_IDLE) ? 1u : 0u;
    }
    return 1u;
}

uint8_t esb_radio_has_pending_evt(void)
{
    return s_tx_done ? 1u : 0u;
}

#define INGESB_CHECK_FULL_ACTIVE()                                                                 \
    if (((io_read(AON2_CTRL_BASE + 0x54) >> 12) & 0xFu) != 0x2u)                                   \
    {                                                                                              \
        SET_REG_BIT(((volatile uint32_t *)(AON2_CTRL_BASE + 0x84)), 1);                            \
        while (((io_read(AON2_CTRL_BASE + 0x54) >> 12) & 0xFu) != 0x2u)                            \
            ;                                                                                      \
    }

void esb_radio_lle_init_patch(void)
{
    INGESB_CHECK_FULL_ACTIVE();
    ingesb_lle_init();
}
