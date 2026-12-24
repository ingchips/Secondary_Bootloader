#include <stdio.h>
#include "mode_ble.h"
#include "rt_mode.h"
#include "rt_pm.h"
#include "rt_noos.h"
#include "board.h"
#include "app_main.h"
#include "esb_radio.h"
#include "uart_console.h"
#include "platform_api.h"
#include "att_db.h"
#include "gap.h"
#include "sm.h"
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

#define BLE_INVALID_CONN_HANDLE     0xFFFFu
#define HCI_OPCODE_HCI_RESET        0x0C03u
#define HCI_OPCODE_LE_SET_EXT_ADV   0x2039u
#define BLE_SWITCH_TIMEOUT_US       3000000u

typedef enum
{
    BLE_EXIT_IDLE = 0,
    BLE_EXIT_W4_DISCONNECT,
    BLE_EXIT_W4_ADV_STOP,
    BLE_EXIT_W4_SM_RETRY,
    BLE_EXIT_W4_SM_DISABLE,
    BLE_EXIT_DRAIN_QUEUE,
    BLE_EXIT_DONE,
} ble_exit_state_e;

typedef enum
{
    BLE_ENTER_IDLE = 0,
    BLE_ENTER_W4_HCI_RESET,
    BLE_ENTER_W4_SM_ENABLE,
    BLE_ENTER_W4_ADV_START,
    BLE_ENTER_DONE,
} ble_enter_state_e;

static const ext_adv_set_en_t adv_sets_en[] = { {.handle = 0, .duration = 0, .max_events = 0} };
static const sm_persistent_t s_sm_persistent = {
    .er = {1, 2, 3},
    .ir = {4, 5, 6},
    .identity_addr_type = BD_ADDR_TYPE_LE_RANDOM,
    .identity_addr = {0xC1, 0x22, 0x33, 0x44, 0x55, 0x66},
};

static btstack_packet_callback_registration_t hci_event_callback_registration;
static btstack_packet_callback_registration_t sm_event_callback_registration;
static f_ble_ready_cb s_ready_cb = NULL;

static uint16_t s_conn_handle = BLE_INVALID_CONN_HANDLE;
static uint8_t s_adv_active = 0;
static uint8_t s_adv_enabling = 0;
static uint8_t s_sm_enabled = 0;
static ble_exit_state_e s_exit_state = BLE_EXIT_IDLE;
static ble_enter_state_e s_enter_state = BLE_ENTER_IDLE;
static uint64_t s_sw_start_us = 0;

void mode_ble_set_ready_cb(f_ble_ready_cb cb)
{
    s_ready_cb = cb;
}

static void ble_exit_advance(void)
{
    int sm_ret;

    /* Step 1: Disconnect active link and wait for HCI_EVENT_DISCONNECTION_COMPLETE. */
    if (s_conn_handle != BLE_INVALID_CONN_HANDLE)
    {
        if (s_exit_state != BLE_EXIT_W4_DISCONNECT)
        {
            s_exit_state = BLE_EXIT_W4_DISCONNECT;
            if (gap_disconnect(s_conn_handle) != 0)
            {
                s_conn_handle = BLE_INVALID_CONN_HANDLE;
            }
            else
            {
                return;
            }
        }
        else
        {
            return;
        }
    }

    /* Step 2: Stop extended advertising and wait for HCI Command Complete (0x2039). */
    if (s_adv_active || s_adv_enabling)
    {
        if (s_exit_state != BLE_EXIT_W4_ADV_STOP)
        {
            s_exit_state = BLE_EXIT_W4_ADV_STOP;
            if (gap_set_ext_adv_enable(0, 0, NULL) != 0)
            {
                s_adv_active = 0;
                s_adv_enabling = 0;
            }
            else
            {
                return;
            }
        }
        else
        {
            return;
        }
    }

    /* Step 3: Stop SM private random address timer & disable SM, wait SM_EVENT_IRK_DHK_RESULT. */
    sm_private_random_address_generation_set_mode(GAP_RANDOM_ADDRESS_OFF);
    if (s_sm_enabled)
    {
        if (s_exit_state != BLE_EXIT_W4_SM_DISABLE)
        {
            sm_ret = sm_config(0, IO_CAPABILITY_NO_INPUT_NO_OUTPUT, 0, &s_sm_persistent);
            if (sm_ret == 0)
            {
                s_exit_state = BLE_EXIT_W4_SM_DISABLE;
                return;
            }
            /* SM key derivation already in-flight; wait for its completion then retry. */
            s_exit_state = BLE_EXIT_W4_SM_RETRY;
            return;
        }
        return;
    }

    /* Step 4: Wait until Host queue is drained in safe poll_exit(). */
    s_exit_state = BLE_EXIT_DRAIN_QUEUE;
}

static void ble_enter_start_sm_and_adv(void)
{
    int sm_ret = sm_config(1, IO_CAPABILITY_NO_INPUT_NO_OUTPUT, 0, &s_sm_persistent);
    if (sm_ret == 0)
    {
        s_sm_enabled = 1;
        s_enter_state = BLE_ENTER_W4_SM_ENABLE;
        return;
    }
    /* Fallback if SM is busy: proceed to advertising directly. */
    s_enter_state = BLE_ENTER_W4_ADV_START;
    mode_ble_start_adv();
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

static void sm_packet_handler(uint8_t packet_type, uint16_t channel, const uint8_t *packet, uint16_t size)
{
    uint8_t event;
    (void)channel;
    (void)size;
    if (packet_type != HCI_EVENT_PACKET)
        return;

    event = hci_event_packet_get_type(packet);
    if (event == SM_EVENT_IRK_DHK_RESULT)
    {
        if (s_exit_state == BLE_EXIT_W4_SM_RETRY)
        {
            ble_exit_advance();
        }
        else if (s_exit_state == BLE_EXIT_W4_SM_DISABLE)
        {
            s_sm_enabled = 0;
            ble_exit_advance();
        }
        else if (s_enter_state == BLE_ENTER_W4_SM_ENABLE)
        {
            s_enter_state = BLE_ENTER_W4_ADV_START;
            mode_ble_start_adv();
        }
    }
}

static void user_packet_handler(uint8_t packet_type, uint16_t channel, const uint8_t *packet, uint16_t size)
{
    uint8_t event = hci_event_packet_get_type(packet);
    const btstack_user_msg_t *p_user_msg;
    (void)channel;
    (void)size;
    if (packet_type != HCI_EVENT_PACKET)
        return;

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
    {
        uint16_t opcode = hci_event_command_complete_get_command_opcode(packet);
        uint8_t status = hci_event_command_complete_get_return_parameters(packet)[0];

        if (opcode == HCI_OPCODE_LE_SET_EXT_ADV)
        {
            if (s_exit_state == BLE_EXIT_W4_ADV_STOP)
            {
                s_adv_active = 0;
                s_adv_enabling = 0;
                ble_exit_advance();
            }
            else if (s_adv_enabling)
            {
                s_adv_enabling = 0;
                s_adv_active = (status == 0u) ? 1u : 0u;
                if (s_enter_state == BLE_ENTER_W4_ADV_START)
                {
                    s_enter_state = BLE_ENTER_DONE;
                }
            }
        }
        else if (opcode == HCI_OPCODE_HCI_RESET)
        {
            if (s_enter_state == BLE_ENTER_W4_HCI_RESET)
            {
                /* Controller heap was reset by btstack_reset(): drop stale ESB EM pointers. */
                esb_radio_invalidate_em_ptrs();
                s_conn_handle = BLE_INVALID_CONN_HANDLE;
                s_adv_active = 0;
                s_adv_enabling = 0;
                if (status == 0u)
                {
                    ble_enter_start_sm_and_adv();
                }
                else
                {
                    s_enter_state = BLE_ENTER_DONE;
                }
            }
        }
        break;
    }

    case HCI_EVENT_LE_META:
        switch (hci_event_le_meta_get_subevent_code(packet))
        {
        case HCI_SUBEVENT_LE_ENHANCED_CONNECTION_COMPLETE:
        case HCI_SUBEVENT_LE_ENHANCED_CONNECTION_COMPLETE_V2:
        {
            const le_meta_event_enh_create_conn_complete_t *cmpl =
                decode_hci_le_meta_event(packet, le_meta_event_enh_create_conn_complete_t);
            if (cmpl->status == 0u)
            {
                s_conn_handle = cmpl->handle;
                s_adv_active = 0;
                att_set_db(s_conn_handle, profile_data);
                /* If a switch out started while connecting, immediately disconnect it. */
                if (s_exit_state != BLE_EXIT_IDLE)
                {
                    ble_exit_advance();
                }
            }
            break;
        }
        case HCI_SUBEVENT_LE_ADVERTISING_SET_TERMINATED:
            s_adv_active = 0;
            s_adv_enabling = 0;
            break;
        default:
            break;
        }
        break;

    case HCI_EVENT_DISCONNECTION_COMPLETE:
        s_conn_handle = BLE_INVALID_CONN_HANDLE;
        if (s_exit_state == BLE_EXIT_W4_DISCONNECT)
        {
            ble_exit_advance();
        }
        else if (rt_mode_current() == RT_MODE_BLE && !rt_mode_is_switching())
        {
            s_adv_enabling = 1;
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
    sm_event_callback_registration.callback = &sm_packet_handler;
    sm_add_event_handler(&sm_event_callback_registration);
    return 0;
}

static rt_mode_step_t mode_ble_begin_enter(void)
{
    s_exit_state = BLE_EXIT_IDLE;
    s_sw_start_us = platform_get_us_time();

    /* Whenever 2.4G has touched LLE/EM heap (including 2.4G -> USB -> BLE), reset Controller. */
    if (esb_radio_needs_ble_reset())
    {
        if (btstack_reset() == 0u)
        {
            s_enter_state = BLE_ENTER_W4_HCI_RESET;
            return RT_MODE_STEP_IN_PROGRESS;
        }
        platform_printf("BLE btstack_reset busy/failed\r\n");
        return RT_MODE_STEP_FAILED;
    }

    ble_enter_start_sm_and_adv();
    return (s_enter_state == BLE_ENTER_DONE) ? RT_MODE_STEP_DONE : RT_MODE_STEP_IN_PROGRESS;
}

static rt_mode_step_t mode_ble_poll_enter(void)
{
    if (s_enter_state == BLE_ENTER_DONE)
    {
        s_enter_state = BLE_ENTER_IDLE;
        return RT_MODE_STEP_DONE;
    }
    if ((platform_get_us_time() - s_sw_start_us) >= BLE_SWITCH_TIMEOUT_US)
    {
        platform_printf("BLE enter timeout (state=%u)\r\n", (unsigned)s_enter_state);
        s_enter_state = BLE_ENTER_IDLE;
        return RT_MODE_STEP_FAILED;
    }
    return RT_MODE_STEP_IN_PROGRESS;
}

static rt_mode_step_t mode_ble_begin_exit(void)
{
    s_enter_state = BLE_ENTER_IDLE;
    s_exit_state = BLE_EXIT_IDLE;
    s_sw_start_us = platform_get_us_time();

    ble_exit_advance();
    if (s_exit_state == BLE_EXIT_DRAIN_QUEUE && !rt_noos_has_pending_host_msg())
    {
        s_exit_state = BLE_EXIT_IDLE;
        return RT_MODE_STEP_DONE;
    }
    return RT_MODE_STEP_IN_PROGRESS;
}

static rt_mode_step_t mode_ble_poll_exit(void)
{
    if (s_exit_state == BLE_EXIT_DRAIN_QUEUE)
    {
        if (!rt_noos_has_pending_host_msg())
        {
            s_exit_state = BLE_EXIT_IDLE;
            return RT_MODE_STEP_DONE;
        }
        return RT_MODE_STEP_IN_PROGRESS;
    }
    if ((platform_get_us_time() - s_sw_start_us) >= BLE_SWITCH_TIMEOUT_US)
    {
        platform_printf("BLE exit timeout (state=%u)\r\n", (unsigned)s_exit_state);
        s_exit_state = BLE_EXIT_IDLE;
        return RT_MODE_STEP_FAILED;
    }
    return RT_MODE_STEP_IN_PROGRESS;
}

static void mode_ble_idle(void)
{
    loop_uart_console();
    if (rt_mode_process_switch())
    {
        return;
    }
    if (rt_mode_is_switching())
    {
        return;
    }
    if (board_uart_is_idle() && app_main_loop() == 0)
    {
        rt_pm_ble_idle();
    }
}

static uint32_t mode_ble_query_deep_sleep(void)
{
    return PLATFORM_ALLOW_DEEP_SLEEP | PLATFORM_ALLOW_BLE_ONLY_SLEEP;
}

static const rt_mode_ops_t s_mode_ble_ops = {
    .begin_enter      = mode_ble_begin_enter,
    .poll_enter       = mode_ble_poll_enter,
    .begin_exit       = mode_ble_begin_exit,
    .poll_exit        = mode_ble_poll_exit,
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
    gap_set_adv_set_random_addr(0, s_sm_persistent.identity_addr);
    gap_set_ext_adv_data(0, sizeof(adv_data), (uint8_t *)adv_data);
    gap_set_ext_scan_response_data(0, sizeof(scan_data), (uint8_t *)scan_data);
    s_adv_enabling = 1;
    gap_set_ext_adv_enable(1, sizeof(adv_sets_en) / sizeof(adv_sets_en[0]), adv_sets_en);
}

void mode_ble_register(void)
{
    rt_noos_set_ble_idle_cb(mode_ble_idle);
    rt_mode_register(RT_MODE_BLE, &s_mode_ble_ops);
}
