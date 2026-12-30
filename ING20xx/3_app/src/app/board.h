/**
 * @file    board.h
 * @brief   Board-level clock, peripheral, and PM-hook bridge to vendor `app_main.c`.
 *
 * Centralizes SoC initialization (PLL, Flash clock, BOR, DCDC, UART0) and adapts
 * the vendor `app_main.c` hooks (`app_power_on_init`, `app_sys_sleep_prepare`,
 * `app_sys_wakeup_callback`) into the board initialization and PM callbacks.
 */
#ifndef BOARD_H
#define BOARD_H

#include <stdint.h>
#include "rt_pm.h"

/**
 * @brief Initialize SoC clocks, BOR, DCDC, base peripherals, and call `app_power_on_init()`.
 *
 * Must be called once during `app_main()` before `rt_pm_init()`.
 */
void board_init(void);

/**
 * @brief Re-initialize base board peripherals (UART0) at boot and after Deep Sleep wakeup.
 *
 * Exported with the original symbol name so `app_main.c` compatibility is preserved.
 */
void setup_peripherals(void);

/**
 * @brief Platform `PLATFORM_CB_EVT_PUTC` callback writing one character to UART0.
 * @param c      Pointer to character byte to transmit.
 * @param dummy  Unused user context.
 * @return 0 always.
 */
uint32_t board_cb_putc(char *c, void *dummy);

/**
 * @brief  Get the board PM callback table passed to `rt_pm_init()`.
 * @return Pointer to static `rt_pm_board_ops_t` descriptor.
 */
const rt_pm_board_ops_t *board_get_pm_ops(void);

/**
 * @brief 微秒级阻塞延时，适用于 128 MHz HCLK 下的短时等待。
 * @param us 目标延时（微秒）。当前有效范围为 0～214748364，传 0 跳过计数循环。
 *
 * MOVS R1, #20 中的立即数是延时校准系数，决定 us 为 1 时 SUBS/BNE 的循环次数。
 * 当前系数为 20，调用 gm_delay_x1us(10) 时共执行 10 × 20 = 200 次循环。
 * 请在目标板上用示波器测量实际延时，自行调整该系数，使延时尽量接近目标值。
 * 实测延时偏短时增大系数，偏长时减小系数，重新编译后再次测量。
 * 若将系数改为 N（正整数），则 us 最大值为 UINT32_MAX / N（向下取整）。
 * 超出上限时，32 位乘法结果会回绕，实际延时可能大幅缩短。
 *
 * @note 编译器兼容性（Cortex-M3，Thumb）
 *   已用 ArmClang 6.22 和 arm-none-eabi-gcc 10.3.1 检查本函数的汇编输出。
 *   Arm Compiler 5（armcc）和 IAR 未验证。移植时需核对内联汇编语法、
 *   naked/noinline 属性及 .ram_code 的链接位置，必要时改用独立汇编文件。
 *
 * @note 优化等级与计时精度
 *   在 -O0、-O1、-O2、-O3、-Os 下，从入口到 BX LR 均为 6 条指令，
 *   循环仅用寄存器。优化可能改变调用处的栈访问和 GPIO 操作，影响实测脉宽。
 *   更换编译器、优化等级或启用 LTO 后，应复查最终反汇编并用示波器核对脉宽。
 *   HCLK 改变后需重新标定系数。中断也会延长实际等待时间。
 */
void gm_delay_x1us(uint32_t us);

#endif
