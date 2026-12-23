#include "uart_console.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "platform_api.h"
#include "rt_mode.h"
#include "mode_24g.h"

typedef void (*f_cmd_handler)(const char *param);

typedef struct
{
    const char *cmd;
    f_cmd_handler handler;
} cmd_t;

typedef struct
{
    uint8_t busy;
    uint16_t size;
    char buf[56];
} str_buf_t;

static str_buf_t s_input = {0};
static str_buf_t s_output = {0};
static volatile uint8_t s_cmd_pending = 0;

static void tx_data(const char *d, const uint16_t len);

static const char s_help[] =
    "commands:\n"
    "h/?                      show this\n"
    "ble                      switch to BLE (adv + Deep Sleep)\n"
    "usb                      switch to USB (Suspend -> low-freq WFI)\n"
    "24g                      switch to 2.4G (active low-freq WFI)\n"
    "lp                       enable 2.4G 500ms TX + Deep Sleep\n"
    "lp0                      disable 2.4G Deep Sleep (back to WFI)\n"
    "stat                     show PM/LP stats\n"
    "short                    test short-window (<100 cycles) guard\n"
    "cali [sec]               set 32K periodic cali period (default 10s)\n";

static void cmd_help(const char *param)
{
    (void)param;
    tx_data(s_help, (uint16_t)(strlen(s_help) + 1));
}

static void cmd_switch_to_ble(const char *param)
{
    (void)param;
    rt_mode_request(RT_MODE_BLE);
}

static void cmd_switch_to_24g(const char *param)
{
    (void)param;
    rt_mode_request(RT_MODE_24G);
}

static void cmd_switch_to_usb(const char *param)
{
    (void)param;
    rt_mode_request(RT_MODE_USB);
}

static void cmd_lowpower(const char *param)
{
    (void)param;
    mode_24g_lowpower_enable();
}

static void cmd_lowpower_off(const char *param)
{
    (void)param;
    mode_24g_lowpower_disable();
    platform_printf("disable lowpower\r\n");
}

static void cmd_stat(const char *param)
{
    (void)param;
    mode_24g_print_stats();
}

static void cmd_short(const char *param)
{
    (void)param;
    mode_24g_test_short_window();
}

static void cmd_cali(const char *param)
{
    int sec = (param != NULL && *param != '\0') ? atoi(param) : 10;
    if (sec < 2)
    {
        sec = 2;
    }
    platform_config(PLATFORM_CFG_RT_CLK_CALI_PERIOD, (uint32_t)sec);
    platform_printf("cali period: %ds\r\n", sec);
}

static const cmd_t s_cmds[] =
{
    { .cmd = "h",     .handler = cmd_help          },
    { .cmd = "?",     .handler = cmd_help          },
    { .cmd = "usb",   .handler = cmd_switch_to_usb },
    { .cmd = "ble",   .handler = cmd_switch_to_ble },
    { .cmd = "24g",   .handler = cmd_switch_to_24g },
    { .cmd = "lp",    .handler = cmd_lowpower      },
    { .cmd = "lp0",   .handler = cmd_lowpower_off  },
    { .cmd = "stat",  .handler = cmd_stat          },
    { .cmd = "short", .handler = cmd_short         },
    { .cmd = "cali",  .handler = cmd_cali          },
};

static void handle_command(char *cmd_line)
{
    static const char unknown_cmd[] = "unknown command\n";
    char *param = cmd_line;
    size_t i;

    while (*param)
    {
        if (*param == ' ')
        {
            *param = '\0';
            param++;
            break;
        }
        param++;
    }

    for (i = 0; i < sizeof(s_cmds) / sizeof(s_cmds[0]); i++)
    {
        if (strcasecmp(s_cmds[i].cmd, cmd_line) == 0)
        {
            s_cmds[i].handler(param);
            return;
        }
    }

    tx_data(unknown_cmd, (uint16_t)(strlen(unknown_cmd) + 1));
    cmd_help(NULL);
}

static void append_data(str_buf_t *buf, const char *d, const uint16_t len)
{
    if (buf->size + len > sizeof(buf->buf))
        buf->size = 0;

    if (buf->size + len <= sizeof(buf->buf))
    {
        memcpy(buf->buf + buf->size, d, len);
        buf->size += len;
    }
}

uint8_t uart_console_has_pending(void)
{
    return s_cmd_pending ? 1u : 0u;
}

void loop_uart_console(void)
{
    if (s_cmd_pending)
    {
        handle_command(s_input.buf);
        s_input.size = 0;
        s_input.busy = 0;
        s_cmd_pending = 0;
    }
}

void console_rx_data(const char *d, uint8_t len)
{
    if (s_input.busy)
    {
        return;
    }

    if (0 == s_input.size)
    {
        while ((len > 0) && ((*d == '\r') || (*d == '\n')))
        {
            d++;
            len--;
        }
    }
    if (len == 0) return;

    append_data(&s_input, d, len);

    if ((s_input.size > 0) &&
        ((s_input.buf[s_input.size - 1] == '\r') || (s_input.buf[s_input.size - 1] == '\n')))
    {
        int16_t t = (int16_t)s_input.size - 2;
        while ((t > 0) && ((s_input.buf[t] == '\r') || (s_input.buf[t] == '\n'))) t--;
        s_input.buf[t + 1] = '\0';
        s_input.busy = 1;
        s_cmd_pending = 1;
    }
}

static void tx_data(const char *d, const uint16_t len)
{
    if ((s_output.size == 0) && (d[len - 1] == '\0'))
    {
        puts(d);
        return;
    }

    append_data(&s_output, d, len);

    if ((s_output.size > 0) && (s_output.buf[s_output.size - 1] == '\0'))
    {
        puts(s_output.buf);
        s_output.size = 0;
    }
}

uint8_t *console_get_clear_tx_data(uint16_t *len)
{
    *len = s_output.size;
    s_output.size = 0;
    return (uint8_t *)s_output.buf;
}
