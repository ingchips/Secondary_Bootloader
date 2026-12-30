# 3_app 三模热切换 Demo

本工程基于 ING20xx ROM Platform 的 NoOS 模式，支持通过 UART0 在 2.4G ESB、USB HID 和 BLE 之间切换，无需复位。**上电默认进入 2.4G，发送 `lp` 后才开启 500 ms 周期发包和深睡测试。**

## 构建与启动

1. 用 Keil µVision 打开 [app.uvprojx](app.uvprojx)，选择 `Target 1`。工程使用 Arm Compiler 6.22，构建成功后由 `fromelf` 在工程根目录生成 `app.bin`。
2. 按 [flash_download.ini](flash_download.ini) 核对下载串口和镜像地址。二级引导 `secondary_bootloader.bin` 位于 `0x02002000`，ING208xx 的 `platform.bin` 位于 `0x02008000`，应用 `app.bin` 位于 `0x0200E000`。
3. 将 UART0 终端设为 **115200、8N1**。协议栈进入 `HCI_STATE_WORKING` 后，应用注册三种模式。看到 `mode: 2.4G` 后即可发送命令。

## 串口命令

每次发送一条命令，以 CR、LF 或 CRLF 结束。模式切换异步执行，等串口打印目标模式后再发送下一条命令。重复选择当前模式会被忽略。

| 命令 | 行为 |
| --- | --- |
| `h` / `?` | 显示命令列表 |
| `24g` | 进入 2.4G 并发送一个 ESB 测试包，空闲时允许降频 WFI |
| `usb` | 启用 USB HID，等待主机枚举 |
| `ble` | 切换到 BLE，启动可连接广播 |
| `lp` | 在 2.4G 模式下开启 500 ms 周期发包，射频空闲时允许 Deep Sleep |
| `lp0` | 停止周期发包，关闭 2.4G 深睡测试 |
| `stat` | 打印 2.4G 周期发包和电源管理统计 |
| `short` | 在 2.4G 模式下关闭周期测试，验证短窗口跳过休眠的逻辑 |
| `cali [sec]` | 设置 32K 周期校准间隔，省略参数时设为 10 秒，最小 2 秒 |

## 2.4G 发包与深睡测试

1. 将 ESB 接收端设为 **2443 MHz、2 Mbps**，地址为 `B3 B3 B3 B3`。进入 2.4G 时应收到一个载荷为 `01 FE` 的免应答测试包。
2. 发送 `lp`，看到 `enable lowpower` 后观察接收端和电流波形。平台定时器每 500 ms 触发一次发包请求。若遇到 32K 校准忙，主循环保留请求，待射频空闲后重试。
3. 在设备清醒时发送 `stat`。观察 `tick` 是否递增、`delta` 是否接近 500000 µs，以及 `defer` 是否增加。结合 `before`、`normal`、`mode` 和电流波形判断深睡情况。串口会打印 `2.4G TX complete`，测量时需考虑日志发送时间。
4. 发送 `lp0` 停止测试。切出 2.4G 也会取消周期定时器，切回后需重新发送 `lp`。

UART0 未配置为深睡唤醒源，深睡期间发出的命令可能收不到。可在定时唤醒后的清醒窗口重发。

发送 `short` 可单独验证短窗口保护。应用设置 3 个时隙（1.875 ms）的定时器。若 Platform 返回的可睡眠时间小于 100 个 32K 时钟周期，框架跳过本次休眠，串口输出 `short ok` 和 `result=1`。

## USB HID 挂起与恢复

发送 `usb`，用数据线连接主机并确认 HID 枚举完成。让主机连续挂起设备满 2 秒，应用将 HCLK 和 Flash 时钟降至 PLL / 15（25.6 MHz）并进入 WFI，同时保留 USB 48 MHz 时钟。主机恢复或触发总线复位后，检查设备能否继续通信。仅接电源时没有 USB 总线唤醒事件。

## BLE 广播与模式切换

发送 `ble`，看到 `mode: BLE` 后使用 BLE 扫描工具检查可连接广播。当前[广播数据](data/advertising.adv)和[扫描响应](data/scan_response.adv)均未配置设备名称，可对照切换前后的扫描列表识别设备。连接后主动断开，检查设备是否恢复广播。

可依次发送 `24g`、`usb`、`ble`、`24g`，分别验证 ESB 收包、USB 枚举、BLE 广播和切回后的 ESB 收包。启动流程、低功耗接口和业务接入示例见[架构与开发指南](doc/architecture_and_usage.md)。
