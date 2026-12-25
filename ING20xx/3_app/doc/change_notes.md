# 3_app 改动说明

本次变更基于 `bare` 分支的 `59fa484`。对照架构指南第 2～5 节时，休眠接口、ESB 恢复时机和唤醒回调以本次实现为准。

## 2.4G 周期发包与 ESB 恢复

启用 `lp` 后，500 ms 周期定时器置位发包请求。主循环先处理模式切换，再处理周期请求。每次尝试周期发包时，主循环确认 ESB 空闲，申请 FACT，成功后重新初始化 LLE、配置地址并启动发送。首次进入 2.4G 时的测试包仍由 `esb_radio_start()` 发送。

| 代码位置 | 改动与影响 |
| --- | --- |
| [mode_24g_handle_tick](../src/app/mode_24g.c#L59) | 将射频恢复移至空闲检查之后。FACT 或发送返回 `PLATFORM_LLE_ERR_BUSY` 时保留待发请求，增加 `defer` 计数，本轮等待上限为 200 个 32K 周期（约 6.1 ms）。 |
| [esb_radio_wakeup_resume](../src/app/esb_radio.c#L125) 和 [接口声明](../src/app/esb_radio.h#L70) | 新接口返回 FACT 申请结果。失败时立即返回，避免继续访问 LLE。超时或冲突会打印错误并跳过本次发包，下一周期再试。 |
| [esb_radio_send_test](../src/app/esb_radio.c#L143) | 删除发包函数内的按需恢复调用。周期发包由上层负责恢复。删除 `esb_radio_has_pending_evt()`，主循环继续轮询发送完成事件。 |
| [ESB 状态变量](../ESB_lib/ING_ESB_source/ing_esb_920.c#L1169) 和 [接口声明](../ESB_lib/ING_ESB_source/ing_esb_920.h#L501) | 删除 `s_esb_need_restore`、读写接口以及 ESB 启停和模式切换时的标志清零。 |
| [_ESB_IrqHandler](../ESB_lib/ING_ESB_source/ing_esb_920.c#L1300) | 删除恢复期间拦截 FUN、ERR、AES 中断的分支及专用宏。常规 FUN 中断仍交给 `mode_esb_ble_isr()`。 |

## 休眠入口和唤醒回调

| 代码位置 | 改动与影响 |
| --- | --- |
| [rt_pm_24g_idle](../src/framework/rt_pm.c#L150) 和 [rt_noos_enter_platform_sleep](../src/framework/rt_noos.c#L223) | 两个接口均只接收 `uint32_t max_cycles`。删除 `can_sleep` 参数和 `mode_24g_can_idle()`。同步更新 BLE、2.4G 和 `short` 测试调用。临界区仍检查 Host 消息和 Controller 待处理事件。 |
| [mode_24g_query_deep_sleep](../src/app/mode_24g.c#L141) | 低功耗开启且射频空闲时，允许 Platform 选择 Deep Sleep 或 BLE-only Sleep。待发标志用于限制等待时长。 |
| [睡前准备](../src/framework/rt_pm.c#L97) 和 [唤醒处理](../src/framework/rt_pm.c#L113) | 两种睡眠模式共用板级回调和 GPIO 保持流程。已准备时按 B、A 顺序锁存，唤醒时按 A、B 顺序释放。正常唤醒总数包含 BLE-only 唤醒，后者另计入 `ble_only_wakeup_cnt`。未执行准备的回调只增加 `aborted_unprepared_cnt`。 |
| [board_after_wakeup](../src/app/board.c#L115) | 正常唤醒和已准备后中止都调用 `setup_peripherals()` 恢复 UART0，再把原因传给 `app_sys_wakeup_callback()`。移除原来的 ESB 标记和中止时单独调用 `app_hardware_init()` 的分支。 |

## USB 与串口

- [mode_usb_can_wfi](../src/app/mode_usb.c#L42) 在 [rt_pm_wfi_usb](../src/framework/rt_pm.c#L50) 关闭中断后复查挂起状态并读取 64 位时间戳。连续挂起满 2 秒后置位 `s_usb_enable_lowpower`，后续 WFI 唤醒跳过重复计时。恢复、复位、重新枚举、发送活动和 USB 启停等事件清除挂起与低功耗标志。
- [串口主循环](../src/app/uart_console.c#L158) 继续处理命令。删除 `uart_console_has_pending()` 及其休眠判断。若命令恰在主循环处理后、休眠前到达，执行可能延至下次唤醒。

## 构建与验证

Keil µVision 使用 Arm Compiler 6.22 完整重建 `app.uvprojx` 的 `Target 1`，0 错误、0 警告。同步更新工程分组和 `app.bin`。链接映射显示镜像从 `0x0200E000` 开始，大小为 43,808 字节，两个 RAM 区均在分配范围内。

以下行为待上板验证。

- 发送 `24g`、`lp`，对照接收端和 `stat` 检查唤醒首包、500 ms 周期及 32K 校准忙后的重试。重点观察 Controller 维护期间产生的定时事件是否延至下一次唤醒。
- USB 挂起不足 2 秒时恢复，再挂起满 2 秒，确认重新计时和唤醒后时钟恢复。
- 执行 2.4G → USB → BLE → 2.4G，检查 BLE 广播、ESB 发包及正常和中止唤醒后的 UART0。
