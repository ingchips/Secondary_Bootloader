#include "rt_mode.h"
#include "rt_pm.h"
#include "rt_noos.h"
#include "platform_api.h"

static const rt_mode_ops_t *s_ops[RT_MODE_MAX] = {0};
static rt_mode_e s_current = RT_MODE_INVALID;
static volatile rt_mode_e s_pending = RT_MODE_INVALID;

static uint32_t mode_query_deep_sleep(void)
{
    if (s_current > RT_MODE_INVALID && s_current < RT_MODE_MAX &&
        s_ops[s_current] != NULL && s_ops[s_current]->query_deep_sleep != NULL)
    {
        return s_ops[s_current]->query_deep_sleep();
    }
    return 0;
}

void rt_mode_init(void)
{
    s_current = RT_MODE_INVALID;
    s_pending = RT_MODE_INVALID;
    rt_pm_set_mode_query_cb(mode_query_deep_sleep);
}

void rt_mode_register(rt_mode_e mode, const rt_mode_ops_t *ops)
{
    if (mode > RT_MODE_INVALID && mode < RT_MODE_MAX)
    {
        s_ops[mode] = ops;
    }
}

static void apply_switch(rt_mode_e target)
{
    const rt_mode_ops_t *old_ops;
    const rt_mode_ops_t *new_ops;

    if (target <= RT_MODE_INVALID || target >= RT_MODE_MAX || s_ops[target] == NULL)
    {
        s_pending = RT_MODE_INVALID;
        return;
    }

    rt_pm_lock(RT_PM_LOCK_MODE_SWITCH);

    old_ops = (s_current > RT_MODE_INVALID && s_current < RT_MODE_MAX) ? s_ops[s_current] : NULL;
    if (old_ops != NULL && old_ops->exit != NULL)
    {
        old_ops->exit();
    }

    s_current = target;
    s_pending = RT_MODE_INVALID;

    new_ops = s_ops[s_current];
    if (new_ops->enter != NULL)
    {
        new_ops->enter();
    }
    rt_noos_set_bare_entry(new_ops->run);

    rt_pm_unlock(RT_PM_LOCK_MODE_SWITCH);
    platform_printf("mode: %s\r\n", rt_mode_name(s_current));
}

void rt_mode_start(rt_mode_e initial_mode)
{
    apply_switch(initial_mode);
}

void rt_mode_request(rt_mode_e target_mode)
{
    if (target_mode <= RT_MODE_INVALID || target_mode >= RT_MODE_MAX || target_mode == s_current)
    {
        return;
    }
    s_pending = target_mode;
}

uint8_t rt_mode_switch_pending(void)
{
    return (s_pending != RT_MODE_INVALID && s_pending != s_current) ? 1u : 0u;
}

uint8_t rt_mode_process_switch(void)
{
    const rt_mode_ops_t *cur_ops;
    rt_mode_e target = s_pending;

    if (target == RT_MODE_INVALID || target == s_current)
    {
        return 0;
    }

    cur_ops = (s_current > RT_MODE_INVALID && s_current < RT_MODE_MAX) ? s_ops[s_current] : NULL;
    if (cur_ops != NULL && cur_ops->can_switch_out != NULL && !cur_ops->can_switch_out())
    {
        return 0;
    }

    apply_switch(target);
    return 1;
}

rt_mode_e rt_mode_current(void)
{
    return s_current;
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
