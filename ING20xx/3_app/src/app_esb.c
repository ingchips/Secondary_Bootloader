#include "app_esb.h"
#include "platform_api.h"
#include "profile.h"

static INGESB_Config_t config = {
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

static const ing_esb_payload_t test_packet = {
    .pipe = 0,
    .DataLen = 2,
    .noack = 1,
    .Data = {0x01, 0xFE},
};

static volatile uint8_t tx_done;
static uint8_t initialized;

static void esb_event(void)
{
    tx_done = 1;
}

ingesb_status_t app_esb_start(void)
{
    ingesb_status_t status;
    if (!initialized)
    {
        ingesb_set_irq_callback(INGESB_CB_EVENT, esb_event);
        status = ingesb_switch_to_ESB(&config);
        if (status != INGESB_SUCCESS)
            return status;

        ingesb_set_address_enable();
        initialized = 1;
    }

    tx_done = 0;
    status = ingesb_start_tx(test_packet);
    if (status != INGESB_SUCCESS)
        app_esb_stop();

    return status;
}

static ingesb_work_state_t app_24g_idle_detect(void)
{
    ingesb_work_state_t state = INGESB_STATE_IDLE;
    ingesb_status_t status = ingesb_get_state(&state);
    return state;
}

uint8_t app_24g_is_idle(void)
{
    if (ing_ble_esb_state_get() == MODE_ESB)
    {
        return app_24g_idle_detect() == INGESB_STATE_IDLE ? 1 : 0;
    }
    return 1;
}

void app_esb_send_test(void)
{
    ingesb_start_tx(test_packet);
}

void app_esb_stop(void)
{
	initialized = 0;
    ingesb_switch_to_BLE();
    tx_done = 0;
}

void app_esb_poll(void)
{
    if (tx_done)
    {
        tx_done = 0;
        platform_printf("2.4G TX complete\r\n");
    }
}

#define INGESB_CHECK_FULL_ACTIVE()                                                                 \
    if (((io_read(AON2_CTRL_BASE + 0x54) >> 12) & 0xF) != 0x2)                                     \
    {                                                                                              \
        SET_REG_BIT(((volatile uint32_t *)(AON2_CTRL_BASE + 0x84)), 1);                            \
        while (((io_read(AON2_CTRL_BASE + 0x54) >> 12) & 0xF) != 0x2)                              \
            ;                                                                                      \
    }
void ingesb_lle_init_patch(void)
{
    INGESB_CHECK_FULL_ACTIVE();
    ingesb_lle_init();
}
