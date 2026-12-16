# 3_app USB / 2.4G 热切换 Demo

使用 Keil 打开 `app.uvprojx`，构建 `Target 1`。应用沿用现有二级引导和 ING208xx ROM 配置。

上电后，Realtime 驱动先处理 ROM 协议栈启动。收到 `HCI_STATE_WORKING` 后，下一次 `queue_recv_msg()` 进入应用裸机循环，默认开启 USB HID。之后通过串口选择 USB 或 2.4G，切换过程中无需复位。Demo 保持运行时钟，方便反复观察切换。

UART0 使用 115200、8N1。每次发送一条命令，以 CR、LF 或 CRLF 结束，并等待该命令处理完成。

| 命令 | 行为 |
| --- | --- |
| `24g` | 断开 USB，进入 ESB PTX，在 2443 MHz、2 Mbps 发送一包 `01 FE` |
| `usb` | 停止 ESB，开启 USB HID，由主机重新枚举 |
| `mode` | 查询当前模式 |
| `ble` | 提示 BLE 切换尚未实现 |
| `?` | 显示命令列表 |

上板验证时，保持 USB 线连接，交替发送 `24g` 和 `usb`。观察主机设备是否离线并重新枚举，以及串口是否依次出现 `mode: 2.4G`、`2.4G TX complete` 和 `mode: USB`。无线端可使用同频、同 PHY、地址 `B3 B3 B3 B3` 的 ESB 接收端验证载荷。串口的 TX 完成日志只表示本机收到射频完成事件。
