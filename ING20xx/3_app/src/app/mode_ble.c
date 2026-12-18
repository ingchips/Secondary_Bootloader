#include <stdio.h>
#include "mode_ble.h"
#include "rt_mode.h"
#include "rt_pm.h"
#include "rt_noos.h"
#include "app_main.h"
#include "uart_console.h"
#include "platform_api.h"
#include "att_db.h"
#include "gap.h"
#include "btstack_event.h"
#include "btstack_defines.h"

#include "../../data/gatt.const"

const static uint8_t adv_data[] = {
    #include "../../data/advertising.adv"
};

#include "../../data/advertising.const"

const static uint8_t scan_data[] = {
    #include "../../data/scan_response.adv"
};

#include "../../data/scan_response.const"

const static uint8_t profile_data[] = {
    #include "../../data/gatt.profile"
};

static const ext_adv_set_en_t adv_sets_en[] = { {.handle = 0, .duration = 0, .max_events = 0} };
static btstack_packet_callback_registration_t hci_event_callback_registration;
static f_ble_ready_cb s_ready_cb = NULL;

void mode_ble_set_ready_cb(f_ble_ready_cb cb)
{
    s_ready_cb = cb;
}

static uint16_t att_read_callback(hci_con_handle_t connection_handle, uint16_t att_handle, uint16_t offset,
                                  uint8_t *buffer, uint16_t buffer_size)
{
    (void)connection_handle;
    (void)offset;
    (void)buffer;
    (void)buffer_size;
    switch (att_handle)
    {
    default:
        return 0;
    }
}

static int att_write_callback(hci_con_handle_t connection_handle, uint16_t att_handle, uint16_t transaction_mode,
                              uint16_t offset, const uint8_t *buffer, uint16_t buffer_size)
{
    (void)connection_handle;
    (void)transaction_mode;
    (void)offset;
    (void)buffer;
    (void)buffer_size;
    switch (att_handle)
    {
    default:
        return 0;
    }
}

static void user_msg_handler(uint32_t msg_id, void *data, uint16_t size)
{
    (void)data;
    (void)size;
    switch (msg_id)
    {
    default:
        break;
    }
}

static void user_packet_handler(uint8_t packet_type, uint16_t channel, const uint8_t *packet, uint16_t size)
{
    uint8_t event = hci_event_packet_get_type(packet);
    const btstack_user_msg_t *p_user_msg;
    (void)channel;
    (void)size;
    if (packet_type != HCI_EVENT_PACKET) return;

    switch (event)
    {
    case BTSTACK_EVENT_STATE:
        if (btstack_event_state_get_state(packet) != HCI_STATE_WORKING)
            break;
        if (rt_mode_current() == RT_MODE_INVALID && s_ready_cb != NULL)
        {
            s_ready_cb();
        }
        break;

    case HCI_EVENT_COMMAND_COMPLETE:
        break;

    case HCI_EVENT_LE_META:
        switch (hci_event_le_meta_get_subevent_code(packet))
        {
        case HCI_SUBEVENT_LE_ENHANCED_CONNECTION_COMPLETE:
        case HCI_SUBEVENT_LE_ENHANCED_CONNECTION_COMPLETE_V2:
            att_set_db(decode_hci_le_meta_event(packet, le_meta_event_enh_create_conn_complete_t)->handle,
                       profile_data);
            break;
        default:
            break;
        }
        break;

    case HCI_EVENT_DISCONNECTION_COMPLETE:
        if (rt_mode_current() == RT_MODE_BLE && !rt_mode_switch_pending())
        {
            gap_set_ext_adv_enable(1, sizeof(adv_sets_en) / sizeof(adv_sets_en[0]), adv_sets_en);
        }
        break;

    case ATT_EVENT_CAN_SEND_NOW:
        break;

    case BTSTACK_EVENT_USER_MSG:
        p_user_msg = hci_event_packet_get_user_msg(packet);
        user_msg_handler(p_user_msg->msg_id, p_user_msg->data, p_user_msg->len);
        break;

    default:
        break;
    }
}

uint32_t setup_profile(void *data, void *user_data)
{
    (void)data;
    (void)user_data;
    platform_printf("setup profile\n");
    platform_rt_rc_auto_tune();
    att_server_init(att_read_callback, att_write_callback);
    hci_event_callback_registration.callback = &user_packet_handler;
    hci_add_event_handler(&hci_event_callback_registration);
    att_server_register_packet_handler(&user_packet_handler);
    return 0;
}

static void mode_ble_idle(void)
{
    loop_uart_console();
    if (rt_mode_process_switch())
    {
        return;
    }
    if (app_main_loop() == 0)
    {
        rt_pm_ble_idle();
    }
}

static uint32_t mode_ble_query_deep_sleep(void)
{
    return PLATFORM_ALLOW_DEEP_SLEEP | PLATFORM_ALLOW_BLE_ONLY_SLEEP;
}

static const rt_mode_ops_t s_mode_ble_ops = {
    .enter            = NULL,
    .exit             = NULL,
    .run              = NULL, /* BLE runs inside Platform/Host loop. */
    .can_switch_out   = NULL,
    .query_deep_sleep = mode_ble_query_deep_sleep,
};

void mode_ble_start_adv(void)
{
    gap_set_ext_adv_para(0,
                         CONNECTABLE_ADV_BIT | SCANNABLE_ADV_BIT | LEGACY_PDU_BIT,
                         0x00a1, 0x00a1,
                         PRIMARY_ADV_ALL_CHANNELS,
                         BD_ADDR_TYPE_LE_RANDOM,
                         BD_ADDR_TYPE_LE_PUBLIC,
                         NULL,
                         ADV_FILTER_ALLOW_ALL,
                         0x00,
                         PHY_1M,
                         0,
                         PHY_1M,
                         0x00,
                         0x00);
    gap_set_ext_adv_data(0, sizeof(adv_data), (uint8_t *)adv_data);
    gap_set_ext_scan_response_data(0, sizeof(scan_data), (uint8_t *)scan_data);
    gap_set_ext_adv_enable(1, sizeof(adv_sets_en) / sizeof(adv_sets_en[0]), adv_sets_en);
}

void mode_ble_register(void)
{
    rt_noos_set_ble_idle_cb(mode_ble_idle);
    rt_mode_register(RT_MODE_BLE, &s_mode_ble_ops);
}
