#include "app_esb.h"
#include "platform_api.h"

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
