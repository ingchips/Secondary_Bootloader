#include "rt_mode.h"
#include "rt_pm.h"
#include "rt_noos.h"
#include "platform_api.h"

static const rt_mode_ops_t *s_ops[RT_MODE_MAX] = {0};
static rt_mode_e s_current = RT_MODE_INVALID;
static rt_mode_e s_previous = RT_MODE_INVALID;
static rt_mode_e s_target = RT_MODE_INVALID;
static volatile rt_mode_e s_pending = RT_MODE_INVALID;
static rt_mode_sw_state_e s_sw_state = RT_MODE_SW_IDLE;

static uint8_t is_valid_mode(rt_mode_e mode)
{
    return (mode > RT_MODE_INVALID && mode < RT_MODE_MAX && s_ops[mode] != NULL) ? 1u : 0u;
}

static uint32_t mode_query_deep_sleep(void)
{
    if (s_sw_state != RT_MODE_SW_IDLE || s_pending != RT_MODE_INVALID)
    {
        return 0;
    }
    if (is_valid_mode(s_current) && s_ops[s_current]->query_deep_sleep != NULL)
    {
        return s_ops[s_current]->query_deep_sleep();
    }
    return 0;
}

static void finish_transition(uint8_t ok)
{
    s_sw_state = RT_MODE_SW_IDLE;
    s_target = RT_MODE_INVALID;
    rt_pm_unlock(RT_PM_LOCK_MODE_SWITCH);
    if (ok)
    {
        platform_printf("mode: %s\r\n", rt_mode_name(s_current));
    }
    else
    {
        platform_printf("mode: switch failed (stay %s)\r\n", rt_mode_name(s_current));
    }
}

static uint8_t begin_enter_target(rt_mode_e target)
{
    const rt_mode_ops_t *new_ops;
    rt_mode_step_t step = RT_MODE_STEP_DONE;

    if (!is_valid_mode(target))
    {
        finish_transition(0);
        return 0;
    }

    s_previous = s_current;
    s_current = target;
    s_target = target;
    s_sw_state = RT_MODE_SW_ENTERING;

    new_ops = s_ops[s_current];
    if (new_ops->begin_enter != NULL)
    {
        step = new_ops->begin_enter();
    }

    if (step == RT_MODE_STEP_FAILED)
    {
        /* Do not hand CPU to an uninitialized bare-metal loop on enter failure. */
        s_current = RT_MODE_INVALID;
        rt_noos_set_bare_entry(NULL);
        finish_transition(0);
        return 1;
    }

    /* Switch execution loop so the target mode runs (or drives async poll_enter()). */
    rt_noos_set_bare_entry(new_ops->run);

    if (step == RT_MODE_STEP_DONE)
    {
        finish_transition(1);
    }
    /* For DONE or IN_PROGRESS after mode swap, bare-metal caller must yield. */
    return 1;
}

void rt_mode_init(void)
{
    s_current = RT_MODE_INVALID;
    s_previous = RT_MODE_INVALID;
    s_target = RT_MODE_INVALID;
    s_pending = RT_MODE_INVALID;
    s_sw_state = RT_MODE_SW_IDLE;
    rt_pm_set_mode_query_cb(mode_query_deep_sleep);
}

void rt_mode_register(rt_mode_e mode, const rt_mode_ops_t *ops)
{
    if (mode > RT_MODE_INVALID && mode < RT_MODE_MAX)
    {
        s_ops[mode] = ops;
    }
}

void rt_mode_start(rt_mode_e initial_mode)
{
    if (!is_valid_mode(initial_mode))
    {
        return;
    }
    rt_pm_lock(RT_PM_LOCK_MODE_SWITCH);
    (void)begin_enter_target(initial_mode);
}

void rt_mode_request(rt_mode_e target_mode)
{
    if (!is_valid_mode(target_mode))
    {
        return;
    }
    if (s_sw_state == RT_MODE_SW_IDLE && target_mode == s_current)
    {
        return;
    }
    s_pending = target_mode;
}

uint8_t rt_mode_switch_pending(void)
{
    if (s_sw_state != RT_MODE_SW_IDLE)
    {
        return 1u;
    }
    return (s_pending != RT_MODE_INVALID && s_pending != s_current) ? 1u : 0u;
}

uint8_t rt_mode_is_switching(void)
{
    return rt_mode_switch_pending();
}

rt_mode_sw_state_e rt_mode_switch_state(void)
{
    return s_sw_state;
}

uint8_t rt_mode_process_switch(void)
{
    const rt_mode_ops_t *cur_ops = is_valid_mode(s_current) ? s_ops[s_current] : NULL;
    rt_mode_step_t step;

    if (s_sw_state == RT_MODE_SW_IDLE)
    {
        rt_mode_e next = s_pending;
        if (!is_valid_mode(next) || next == s_current)
        {
            s_pending = RT_MODE_INVALID;
            return 0;
        }
        if (cur_ops != NULL && cur_ops->can_switch_out != NULL && !cur_ops->can_switch_out())
        {
            return 0;
        }

        rt_pm_lock(RT_PM_LOCK_MODE_SWITCH);
        s_target = next;
        s_pending = RT_MODE_INVALID;
        s_sw_state = RT_MODE_SW_EXITING;

        step = (cur_ops != NULL && cur_ops->begin_exit != NULL) ? cur_ops->begin_exit() : RT_MODE_STEP_DONE;
        if (step == RT_MODE_STEP_IN_PROGRESS)
        {
            return 0;
        }
        if (step == RT_MODE_STEP_FAILED)
        {
            finish_transition(0);
            return 0;
        }
        return begin_enter_target(s_target);
    }

    if (s_sw_state == RT_MODE_SW_EXITING)
    {
        step = (cur_ops != NULL && cur_ops->poll_exit != NULL) ? cur_ops->poll_exit() : RT_MODE_STEP_DONE;
        if (step == RT_MODE_STEP_IN_PROGRESS)
        {
            return 0;
        }
        if (step == RT_MODE_STEP_FAILED)
        {
            finish_transition(0);
            return 0;
        }

        /* Honor a newer switch target if user changed mind during async exit. */
        if (is_valid_mode(s_pending))
        {
            s_target = s_pending;
            s_pending = RT_MODE_INVALID;
        }
        return begin_enter_target(s_target);
    }

    /* RT_MODE_SW_ENTERING */
    step = (cur_ops != NULL && cur_ops->poll_enter != NULL) ? cur_ops->poll_enter() : RT_MODE_STEP_DONE;
    if (step == RT_MODE_STEP_IN_PROGRESS)
    {
        return 0;
    }
    finish_transition(step == RT_MODE_STEP_DONE ? 1u : 0u);
    return 0;
}

rt_mode_e rt_mode_current(void)
{
    return s_current;
}

rt_mode_e rt_mode_previous(void)
{
    return s_previous;
}

const char *rt_mode_name(rt_mode_e mode)
{
    switch (mode)
    {
    case RT_MODE_BLE: return "BLE";
    case RT_MODE_24G: return "2.4G";
    case RT_MODE_USB: return "USB";
    default:          return "INVALID";
    }
}
