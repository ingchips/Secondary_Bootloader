#include <stdlib.h>
#include <limits.h>
#include <string.h>
#include <stdio.h>
#include "ingsoc.h"
#include "port_gen_os_driver.h"
#include "platform_api.h"
#include "noos_impl.h"

#ifndef ADDITIONAL_ATTRIBUTE
#define ADDITIONAL_ATTRIBUTE
#endif

typedef void (*f_task_entry)(void *);
typedef void (*f_timer_cb)(void *);
typedef void (*f_plt_timer)(void);

static f_task_entry host_entry = NULL;
static void *host_param = NULL;
static int handle_cnt = 0;
static uint32_t saved_primask;
static unsigned int_lock_cnt;
static volatile uint8_t g_ctrl_pending = 0;
static struct simple_queue *g_host_queue = NULL;
static f_noos_bare_entry g_bare_entry = NULL;
static f_noos_idle_cb g_ble_idle_cb = NULL;
static f_noos_post_sleep_cb g_post_sleep_cb = NULL;

ADDITIONAL_ATTRIBUTE static void enter_critical(void)
{
    uint32_t mask = __get_PRIMASK();
    __disable_irq();

    if (int_lock_cnt++ == 0)
        saved_primask = mask;
}

ADDITIONAL_ATTRIBUTE static void leave_critical(void)
{
    if (--int_lock_cnt == 0)
        __set_PRIMASK(saved_primask);
}

/* Override in profile.h or compiler defines: 1 rounds slots up to a power of
 * two; 0 allocates exactly the requested slots and wraps with a comparison. */
#ifndef NOOS_QUEUE_POWER_OF_TWO
#define NOOS_QUEUE_POWER_OF_TWO 1
#endif

struct simple_queue
{
    uint32_t last_pos; /* Last slot; also the wrap mask in power-of-two mode. */
    int item_size;
    int msg_cnt;
    uint32_t read_pos;
    uint32_t write_pos;
    uint8_t data[0];
};

#define SW_TIMER_NUMBER     8

#define SW_TIMER_CB_OF(id) timer_cb_##id

static void timer_cb(int id);

#define DEF_SW_TIMER(id)    static void SW_TIMER_CB_OF(id)(void) { timer_cb(id); }

DEF_SW_TIMER(0)
DEF_SW_TIMER(1)
DEF_SW_TIMER(2)
DEF_SW_TIMER(3)
DEF_SW_TIMER(4)
DEF_SW_TIMER(5)
DEF_SW_TIMER(6)
DEF_SW_TIMER(7)

struct sw_timer
{
    f_plt_timer plt_cb;
    f_timer_cb cb;
    void *user_data;
    uint32_t timeout_in_625us;
    uint8_t used;
} sw_timers[SW_TIMER_NUMBER] = {
    { .plt_cb = SW_TIMER_CB_OF(0) },
    { .plt_cb = SW_TIMER_CB_OF(1) },
    { .plt_cb = SW_TIMER_CB_OF(2) },
    { .plt_cb = SW_TIMER_CB_OF(3) },
    { .plt_cb = SW_TIMER_CB_OF(4) },
    { .plt_cb = SW_TIMER_CB_OF(5) },
    { .plt_cb = SW_TIMER_CB_OF(6) },
    { .plt_cb = SW_TIMER_CB_OF(7) },
};

static void timer_cb(int id)
{
    if ((id < 0) || (id >= SW_TIMER_NUMBER) || (sw_timers[id].used == 0)) return;
    sw_timers[id].cb(sw_timers[id].user_data);
}

static gen_handle_t timer_create(
        uint32_t timeout_in_ms,
        void *user_data,
        void (* timer_cb)(void *))
{
    // find an unused timer context
    int id;
    for (id = 0; id < SW_TIMER_NUMBER; id++)
        if (sw_timers[id].used == 0) break;
    if (id >= SW_TIMER_NUMBER)
    {
        platform_raise_assertion("noos_impl.c", __LINE__);
        return (gen_handle_t)0;
    }

    sw_timers[id].cb = timer_cb;
    sw_timers[id].user_data = user_data;
    sw_timers[id].timeout_in_625us = timeout_in_ms + timeout_in_ms / 2 + timeout_in_ms / 10;
    sw_timers[id].used = 1;

    // avoid returning 0
    return (gen_handle_t)(&sw_timers[id]);
}

static void timer_start(gen_handle_t timer)
{
    struct sw_timer *p = (struct sw_timer *)timer;
    platform_set_timer(p->plt_cb, p->timeout_in_625us);
}

static void timer_stop(gen_handle_t timer)
{
    struct sw_timer *p = (struct sw_timer *)timer;
    platform_set_timer(p->plt_cb, 0);
}

static void timer_delete(gen_handle_t timer)
{
    struct sw_timer *p = (struct sw_timer *)timer;
    platform_set_timer(p->plt_cb, 0);
    p->used = 0;
}

static gen_handle_t task_create(
        const char *name,
        void (*entry)(void *),
        void *parameter,
        uint32_t stack_size,
        enum gen_os_task_priority priority
    )
{
    if (priority == GEN_TASK_PRIORITY_LOW)
    {
        host_entry = entry;
        host_param = parameter;
    }
    return (gen_handle_t)(++handle_cnt);
}

static gen_handle_t queue_create(int len, int item_size)
{
    struct simple_queue *q;
    uint32_t slots;
    if (len <= 0 || item_size <= 0) return NULL;
    slots = (uint32_t)len;
#if NOOS_QUEUE_POWER_OF_TWO
    /* Round the slot count up once; hot paths wrap with a bit mask. */
    slots = 1;
    while (slots < (uint32_t)len)
        slots <<= 1;
#endif
    if (slots > INT_MAX || slots > ((size_t)-1 - sizeof(*q)) / (size_t)item_size) return NULL;
    q = (struct simple_queue *)malloc(sizeof(*q) + (size_t)slots * (size_t)item_size);
    if (q == NULL) return NULL;
    q->msg_cnt = 0;
    q->last_pos = slots - 1;
    q->item_size = item_size;
    q->read_pos = 0;
    q->write_pos = 0;
    if (g_host_queue == NULL)
    {
        g_host_queue = q;
    }
    return (gen_handle_t)q;
}

static int queue_send_msg(gen_handle_t queue, void *msg)
{
    struct simple_queue *q = (struct simple_queue *)queue;
    uint32_t irq_mask;
    /* Keep the capacity check, payload copy and publication atomic to ISRs.
     * Use a local mask without changing the generic OS critical hooks. */
    irq_mask = __get_PRIMASK();
    __disable_irq();
    if ((uint32_t)q->msg_cnt > q->last_pos)
    {
        __set_PRIMASK(irq_mask);
        return -1;
    }
    memcpy(q->data + (size_t)q->write_pos * q->item_size, msg, q->item_size);
#if NOOS_QUEUE_POWER_OF_TWO
    q->write_pos = (q->write_pos + 1) & q->last_pos;
#else
    if (++q->write_pos > q->last_pos) q->write_pos = 0;
#endif
    q->msg_cnt++;
    __set_PRIMASK(irq_mask);
    return 0;
}

/* Constants required to manipulate the core.  Registers first... */
#define portNVIC_SYSTICK_CTRL_REG			( * ( ( volatile uint32_t * ) 0xe000e010 ) )
#define portNVIC_SYSTICK_LOAD_REG			( * ( ( volatile uint32_t * ) 0xe000e014 ) )
#define portNVIC_SYSTICK_CURRENT_VALUE_REG	( * ( ( volatile uint32_t * ) 0xe000e018 ) )
/* ...then bits in the registers. */
#define portNVIC_SYSTICK_CLK_BIT	        ( 0UL << 2UL )
#define portNVIC_SYSTICK_ENABLE_BIT			( 1UL << 0UL )
#define portNVIC_SYSTICK_INT_BIT			( 1UL << 1UL )


void noos_set_bare_entry(f_noos_bare_entry entry)
{
    g_bare_entry = entry;
}

void noos_set_ble_idle_cb(f_noos_idle_cb cb)
{
    g_ble_idle_cb = cb;
}

void noos_set_post_sleep_cb(f_noos_post_sleep_cb cb)
{
    g_post_sleep_cb = cb;
}

uint8_t noos_has_pending_host_msg(void)
{
    return (g_host_queue != NULL && g_host_queue->msg_cnt > 0) ? 1u : 0u;
}

ADDITIONAL_ATTRIBUTE void noos_platform_maintenance(void)
{
    g_ctrl_pending = 0;
    platform_controller_run();
}

ADDITIONAL_ATTRIBUTE int noos_enter_platform_sleep(uint32_t max_cycles, f_noos_can_sleep_cb can_sleep)
{
    uint32_t cycles = platform_pre_suppress_cycles_and_sleep_processing(max_cycles);
    if (cycles < 100u)
    {
        return 1;
    }

    enter_critical();
    if (noos_has_pending_host_msg() || g_ctrl_pending || (can_sleep && !can_sleep()))
    {
        leave_critical();
        return -1;
    }
    platform_pre_sleep_processing();
    platform_post_sleep_processing();
    if (g_post_sleep_cb != NULL)
    {
        g_post_sleep_cb();
    }
    leave_critical();
    platform_os_idle_resumed_hook();
    return 0;
}

// return 0 if msg received; otherwise failed (timeout)
ADDITIONAL_ATTRIBUTE static int queue_recv_msg(gen_handle_t queue, void *msg)
{
    struct simple_queue *q = (struct simple_queue *)queue;
    uint32_t irq_mask;

    /* Always dequeue pending Host messages first so bare-mode short-yield drains cleanly. */
    if (q->msg_cnt > 0)
    {
        irq_mask = __get_PRIMASK();
        __disable_irq();
        memcpy(msg, q->data + (size_t)q->read_pos * q->item_size, q->item_size);
#if NOOS_QUEUE_POWER_OF_TWO
        q->read_pos = (q->read_pos + 1) & q->last_pos;
#else
        if (++q->read_pos > q->last_pos) q->read_pos = 0;
#endif
        q->msg_cnt--;
        __set_PRIMASK(irq_mask);
        return 0;
    }

    if (g_bare_entry != NULL)
    {
        g_bare_entry();
        return -1;
    }

    noos_platform_maintenance();
    if (q->msg_cnt > 0)
    {
        return -1;
    }

    if (g_ble_idle_cb != NULL)
    {
        g_ble_idle_cb();
    }
    return -1;
}

static gen_handle_t dummy_event_create() { return (gen_handle_t)(++handle_cnt); }
static int dummy_event_wait(gen_handle_t event) { (void)event; return 0; }
ADDITIONAL_ATTRIBUTE static void ctrl_event_set(gen_handle_t event)
{
    (void)event;
    g_ctrl_pending = 1;
}

void noos_start(void)
{
#ifdef ENABLE_SYSTICK
    // If app needs SysTick, it can be enabled like this:
    portNVIC_SYSTICK_LOAD_REG = (RTC_CLK_FREQ / 1000) - 1;    // 1000Hz
    portNVIC_SYSTICK_CURRENT_VALUE_REG = 0UL;
    portNVIC_SYSTICK_CTRL_REG = portNVIC_SYSTICK_ENABLE_BIT | portNVIC_SYSTICK_CLK_BIT | portNVIC_SYSTICK_INT_BIT;
#else
    // let the SysTick run, but do NOT generate interrupt requests
    portNVIC_SYSTICK_CTRL_REG = portNVIC_SYSTICK_ENABLE_BIT | portNVIC_SYSTICK_CLK_BIT;
#endif
    __enable_irq();
    platform_init_controller();
    host_entry(host_param);
}

ADDITIONAL_ATTRIBUTE __attribute ((weak)) void tick_isr(void)
{
}

ADDITIONAL_ATTRIBUTE __attribute ((weak)) void svc_isr(void)
{
}

ADDITIONAL_ATTRIBUTE __attribute ((weak)) void pendsv_isr(void)
{
}

static const gen_os_driver_t driver =
{
    .timer_create = timer_create,
    .timer_delete = timer_delete,
    .timer_start = timer_start,
    .timer_stop = timer_stop,

    .task_create = task_create,
    .event_create = dummy_event_create,
    .event_set = ctrl_event_set,
    .event_wait = dummy_event_wait,

    .queue_create = queue_create,
    .queue_recv_msg = queue_recv_msg,
    .queue_send_msg = queue_send_msg,

    .free = free,
    .malloc = malloc,

    .enter_critical = enter_critical,
    .leave_critical = leave_critical,

    .os_start = noos_start,
    .tick_isr = tick_isr,
    .svc_isr = svc_isr,
    .pendsv_isr = pendsv_isr,
};

const gen_os_driver_t *os_impl_get_driver(void)
{
    int size = 0;
    char *heap = platform_get_rtos_heap_mem(&size);
    platform_printf("heap : %p, size : %d\n", heap, size);
    return &driver;
}

//void platform_get_heap_status(platform_heap_status_t *status)
//{
//    // heap is using malloc/free
//    // how to get unused size?
//    status->bytes_free = 0;
//    status->bytes_minimum_ever_free = 0;
//}
