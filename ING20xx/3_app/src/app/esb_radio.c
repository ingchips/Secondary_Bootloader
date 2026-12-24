#include "esb_radio.h"
#include "rt_common.h"
#include "ingsoc.h"
#include "platform_api.h"

#define ESB_FACT_TIMEOUT_US     5000u
#define LLE_GLB_CTRL_ADDR       0x40110000u
#define APP_LL_DBG_FLAGS_BLE    0x10u   /* LL_FLAG_REDUCE_INSTANT_ERRORS */
#define APP_LL_DBG_FLAGS_24G    32u     /* ROM DBG_FLAG_ISOLATED: mask BLE LLEFUN RX/EVT/ERR */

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
static uint8_t s_ble_reset_needed = 0;

static void esb_event_cb(void)
{
    s_tx_done = 1;
}

ingesb_status_t esb_radio_start(void)
{
    ingesb_status_t status;
    int lle_ret;

    if (!s_initialized)
    {
        lle_ret = platform_lle_acquire_fact(ESB_FACT_TIMEOUT_US);
        if (lle_ret != PLATFORM_LLE_OK)
        {
            platform_printf("2.4G acquire_fact fail: %d\r\n", lle_ret);
            return INGESB_MODE_ERROR;
        }

        lle_ret = platform_lle_set_owner(PLATFORM_LLE_OWNER_EXT_24G);
        if (lle_ret != PLATFORM_LLE_OK)
        {
            platform_printf("2.4G set_owner fail: %d\r\n", lle_ret);
            return INGESB_MODE_ERROR;
        }

        platform_config(PLATFORM_CFG_LL_DBG_FLAGS, APP_LL_DBG_FLAGS_24G);
        ingesb_set_irq_callback(INGESB_CB_EVENT, esb_event_cb);
        status = ingesb_switch_to_ESB(&s_config);
        if (status != INGESB_SUCCESS)
        {
            platform_config(PLATFORM_CFG_LL_DBG_FLAGS, APP_LL_DBG_FLAGS_BLE);
            (void)platform_lle_set_owner(PLATFORM_LLE_OWNER_BLE);
            return status;
        }

        ingesb_set_address_enable();
        s_initialized = 1;
        s_ble_reset_needed = 1;
    }

    s_tx_done = 0;
    status = ingesb_start_tx(s_test_packet);
    if (status != INGESB_SUCCESS)
    {
        s_tx_done = 0;
        (void)esb_radio_stop();
    }
    return status;
}

int esb_radio_stop(void)
{
    if (s_initialized)
    {
        int lle_ret = platform_lle_acquire_fact(ESB_FACT_TIMEOUT_US);
        if (lle_ret != PLATFORM_LLE_OK)
        {
            if (lle_ret != PLATFORM_LLE_ERR_BUSY)
            {
                platform_printf("2.4G stop FACT err: %d\r\n", lle_ret);
            }
            return lle_ret;
        }
        ingesb_switch_to_BLE();
        s_initialized = 0;
    }
    ingesb_set_need_restore(0);
    if (platform_lle_get_owner() != PLATFORM_LLE_OWNER_BLE)
    {
        (void)platform_lle_set_owner(PLATFORM_LLE_OWNER_BLE);
    }
    platform_config(PLATFORM_CFG_LL_DBG_FLAGS, APP_LL_DBG_FLAGS_BLE);
    s_tx_done = 0;
    return PLATFORM_LLE_OK;
}

uint8_t esb_radio_needs_ble_reset(void)
{
    return s_ble_reset_needed;
}

void esb_radio_invalidate_em_ptrs(void)
{
    ingesb_invalidate_em_ptrs();
    s_ble_reset_needed = 0;
}

void esb_radio_on_deep_sleep_wakeup(uint8_t reason)
{
    if (reason == PLATFORM_WAKEUP_REASON_NORMAL &&
        platform_lle_get_owner() == PLATFORM_LLE_OWNER_EXT_24G)
    {
        ingesb_set_need_restore(1);
    }
}

int esb_radio_restore_if_needed(void)
{
    int ret;

    if (!ingesb_get_need_restore())
    {
        return PLATFORM_LLE_OK;
    }

    ret = platform_lle_acquire_fact(ESB_FACT_TIMEOUT_US);
    if (ret != PLATFORM_LLE_OK)
    {
        if (ret != PLATFORM_LLE_ERR_BUSY)
        {
            platform_printf("2.4G restore FACT err: %d\r\n", ret);
        }
        return ret;
    }

    ingesb_lle_init();
    io_write(LLE_GLB_CTRL_ADDR, io_read(LLE_GLB_CTRL_ADDR) & ~0x10000000u);
    ingesb_set_address_enable();
    ingesb_set_need_restore(0);
    return PLATFORM_LLE_OK;
}

int esb_radio_send_test(void)
{
    int ret;

    if (!s_initialized)
    {
        return PLATFORM_LLE_ERR_BUSY;
    }
    ret = esb_radio_restore_if_needed();
    if (ret != PLATFORM_LLE_OK)
    {
        return ret;
    }

    s_tx_done = 0;
    if (ingesb_start_tx(s_test_packet) != INGESB_SUCCESS)
    {
        s_tx_done = 0;
        return PLATFORM_LLE_ERR_BUSY;
    }
    return PLATFORM_LLE_OK;
}

void esb_radio_poll(void)
{
    if (s_tx_done)
    {
        s_tx_done = 0;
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
