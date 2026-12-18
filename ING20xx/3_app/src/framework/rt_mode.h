#ifndef RT_MODE_H
#define RT_MODE_H

#include <stdint.h>

typedef enum
{
    RT_MODE_INVALID = 0,
    RT_MODE_BLE,
    RT_MODE_24G,
    RT_MODE_USB,
    RT_MODE_MAX,
} rt_mode_e;

typedef struct
{
    void (*enter)(void);
    void (*exit)(void);
    void (*run)(void);                   /* NULL for BLE; non-NULL for bare-metal while(1) modes. */
    uint8_t (*can_switch_out)(void);     /* Optional; NULL means always switchable. */
    uint32_t (*query_deep_sleep)(void);  /* Returns PLATFORM_ALLOW_* flags or 0. */
} rt_mode_ops_t;

void rt_mode_init(void);
void rt_mode_register(rt_mode_e mode, const rt_mode_ops_t *ops);
void rt_mode_start(rt_mode_e initial_mode);

void rt_mode_request(rt_mode_e target_mode);
uint8_t rt_mode_switch_pending(void);
uint8_t rt_mode_process_switch(void);

rt_mode_e rt_mode_current(void);
const char *rt_mode_name(rt_mode_e mode);

#endif
