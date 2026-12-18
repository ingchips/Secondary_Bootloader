# ING20xx 多模裸机（NoOS）应用架构与使用说明

本文档说明 `ING20xx/3_app` 重构后的软件分层架构、对外接口职责以及客户基于 `while(1)` 接入 2.4G / USB / BLE 业务的标准方式。

---

## 1. 设计目标与核心思路

本工程基于 ING20xx ROM Platform 的 **NoOS（无 FreeRTOS）** 运行模式，解决多模外设（键盘/鼠标/Dongle 等）在 **2.4G / USB 裸机开发** 与 **复用 Platform 低功耗能力** 之间的矛盾：

1. **应用主导主循环**：2.4G 与 USB 模式拥有独立的裸机 `while(1)` 主循环，客户按传统单片机方式编写扫描、状态机和收发逻辑，无需创建任务或通过消息队列驱动业务。
2. **复用原位深睡与电源管理**：通过框架层按需调用 Platform 维护与原位 Deep Sleep 链，唤醒后从 `while(1)` 原位继续执行，保留普通 RAM 与 32K 周期校准能力。
3. **底座与业务彻底解耦**：明确切分 `src/framework/`（原厂底座）与 `src/app/`（业务层），采用严格单向依赖，同时完整保留原厂 [app_main.c](../src/app_main.c)、`bsp/` 与 `IAP/` 架构。

---

## 2. 目录分层与依赖关系

```mermaid
flowchart TD
    APP["应用层 src/app/<br/>main / board / mode_24g / mode_usb / mode_ble / esb_radio / uart_console"]
    VEND["原厂业务钩子<br/>src/app_main.c (保持不变)"]
    FW_MODE["框架层：模式调度<br/>src/framework/rt_mode"]
    FW_PM["框架层：电源管理<br/>src/framework/rt_pm"]
    FW_NOOS["框架层：NoOS 底座<br/>src/framework/rt_noos"]
    FW_COM["公共宏<br/>src/framework/rt_common.h"]
    SDK["ING20xx ROM Platform / SDK / BSP / ESB_lib"]

    APP --> VEND
    APP --> FW_MODE
    APP --> FW_PM
    FW_MODE --> FW_PM
    FW_PM --> FW_NOOS
    FW_PM --> FW_COM
    FW_NOOS --> SDK
```

**依赖规则**：上层只能向下调用框架接口；底层框架绝不 `#include` 任何业务头文件，需要通知上层时一律通过启动时注册的回调结构体（如 `rt_pm_board_ops_t`、`rt_mode_ops_t`）。

### 目录结构一览

```text
ING20xx/3_app/src/
├── framework/                  # 【原厂底座：客户原则上只需调用 API，无需改动】
│   ├── rt_common.h             # 公共宏（_RAM_CODE_、app_printf、log_printf、SET_REG_BIT）
│   ├── rt_noos.h / .c          # NoOS OS Driver、Host 队列、Platform 维护与睡眠原语
│   ├── rt_pm.h / .c            # 统一 PM 锁、降频 WFI(RF/USB)、睡前/唤醒配对状态机、2.4G 空闲入口
│   └── rt_mode.h / .c          # 轻量多模调度器：管理 BLE / 2.4G / USB 的注册与安全切换
│
├── app/                        # 【业务层：客户直接在此编写产品逻辑】
│   ├── main.c                  # 系统入口：绑定 Platform 回调表、初始化板级与框架、注册三模
│   ├── board.h / .c            # 板级时钟/DCDC/BOR/UART0 收口，桥接原厂 app_main.c 钩子
│   ├── mode_24g.h / .c         # 2.4G 模式 while(1) 主循环与低功耗控制
│   ├── mode_usb.h / .c         # USB 模式 while(1) 主循环与 Suspend 降频 WFI
│   ├── mode_ble.h / .c         # BLE Profile、GATT/HCI 事件处理与模式注册
│   ├── esb_radio.h / .c        # 纯 ESB 射频收发封装（自动维护 RT_PM_LOCK_RADIO_TX）
│   ├── profile.h               # 薄兼容头（保持 app_main.c / bsp / IAP 零改动编译）
│   └── uart_console.h / .c     # 串口调试命令行（量产可整文件移除）
│
├── app_main.h / .c             # 【原厂应用钩子文件，原封保留】
├── startup_ing2000.s           # 启动文件（MSP 栈已扩至 4 KB）
├── bsp/                        # USB HID / Timer 驱动（原封保留）
└── IAP/                        # 二级 Boot 升级接口（原封保留）
```

---

## 3. 启动、运行与低功耗流程

```mermaid
flowchart TD
    A["Secondary Bootloader -> Platform Companion -> ROM Platform"] --> B["app_main() (src/app/main.c)"]
    B --> C["board_init() + rt_pm_init(board_pm_ops) + 注册 evt_cb_table"]
    C --> D["返回 NoOS Driver -> noos_start() -> Host 启动"]
    D --> E["收到 HCI_STATE_WORKING"]
    E --> F["on_bt_stack_ready(): 注册 BLE/2.4G/USB 并启动初始模式 (2.4G)"]
    F --> G{"当前模式"}

    G -->|RT_MODE_24G| H["mode_24g_run() while(1)"]
    H --> H1["1. 客户业务 + app_main_loop + esb_radio_poll"]
    H1 --> H2["2. rt_mode_process_switch() 优先处理切模式"]
    H2 --> H3["3. rt_pm_24g_idle()"]
    H3 -->|活跃态| H4["rt_pm_wfi_rf(): 降 PLL 频 + WFI"]
    H3 -->|低功耗态| H5["Platform 维护 -> 原位 Deep Sleep -> 原位唤醒"]
    H4 --> H
    H5 --> H

    G -->|RT_MODE_USB| U["mode_usb_run() while(1)"]
    U --> U1["USB 业务 + 切模式检查"]
    U1 --> U2["Suspend >= 2s -> rt_pm_wfi_usb() (保留 48MHz)"]
    U2 --> U

    G -->|RT_MODE_BLE| B1["Host 事件循环 + mode_ble_idle() -> rt_pm_ble_idle()"]
    B1 --> G
```

### 深睡与唤醒配对保护机制（`rt_pm.c`）

`rt_pm` 内部维护 `s_sleep_prepared` 标志，保证 `BEFORE_DEEP_SLEEP` 与唤醒恢复严格配对：

| 场景 | 框架行为 |
| :--- | :--- |
| 正常深睡并唤醒 (`NORMAL`) | 解除 Group A/B IO Retention → 调用 `setup_peripherals()` → 调用 `app_sys_wakeup_callback(NORMAL)` |
| 已执行睡前准备但深睡被中止 (`ABORTED`) | 解除 Group A/B IO Retention → 调用 `app_hardware_init()` → 调用 `app_sys_wakeup_callback(ABORTED)` |
| 尚未执行睡前准备即被中止 | 直接计数 `aborted_unprepared_cnt`，不重复操作 IO 或外设 |
| 异常未触发唤醒回调（临界区兜底） | `rt_pm_post_sleep_check()` 自动兜底解除 IO Retention，杜绝 IO 锁死 |

---

## 4. 对外模块接口速查

各头文件均已提供完整的英文 Doxygen 注释，核心对外接口如下：

### 4.1 电源管理：`rt_pm.h`

| 接口 | 说明 |
| :--- | :--- |
| `rt_pm_init(ops)` | 初始化 PM 模块并绑定板级回调（`can_sleep` / `before_sleep` / `after_wakeup`） |
| `rt_pm_lock(mask)` / `rt_pm_unlock(mask)` | 获取/释放 PM 锁（中断安全）。任意锁非零即禁止 Deep Sleep |
| `rt_pm_get_locks()` / `rt_pm_can_deep_sleep()` | 查询当前锁位图 / 是否满足进深睡的锁条件 |
| `rt_pm_wfi_rf(can_wfi)` | 无线模式降频 WFI（PLL 384 MHz → ~6.1 MHz，唤醒后自动恢复） |
| `rt_pm_wfi_usb(can_wfi)` | USB 安全降频 WFI（保持 PLL 384 MHz / USB 48 MHz，仅分频 HCLK/Flash） |
| `rt_pm_24g_idle(deep_sleep_en, deadline_us, timer_armed, can_sleep)` | 2.4G `while(1)` 一行式空闲入口：自动处理 Host 让出、Controller 维护、短窗口保护、深睡或降频 WFI |
| `rt_pm_ble_idle()` | BLE 模式空闲睡眠入口 |
| `rt_pm_get_stats()` | 获取深睡/中止/短窗口跳过等统计计数，用于调试与压测 |

**内置 PM 锁定义（`rt_pm_lock_t`）**：
- `RT_PM_LOCK_RADIO_TX`：2.4G 发包进行中（由 `esb_radio` 自动加解锁）
- `RT_PM_LOCK_RADIO_RX`：2.4G 接收窗口进行中
- `RT_PM_LOCK_RADIO_RESTORE`：深睡唤醒后射频恢复中
- `RT_PM_LOCK_UART_TX`：串口发送中
- `RT_PM_LOCK_USB`：USB 模式激活中（禁止深睡）
- `RT_PM_LOCK_MODE_SWITCH`：模式切换中
- `RT_PM_LOCK_USER_ACTIVE`：用户业务活跃期（仅允许降频 WFI，禁止深睡）

### 4.2 模式框架：`rt_mode.h`

| 接口 | 说明 |
| :--- | :--- |
| `rt_mode_init()` | 初始化模式框架并向 `rt_pm` 注册模式睡眠查询回调 |
| `rt_mode_register(mode, ops)` | 注册指定模式的生命周期描述符（`enter` / `exit` / `run` / `can_switch_out` / `query_deep_sleep`） |
| `rt_mode_start(initial_mode)` | 启动初始模式（当前默认 `RT_MODE_24G`） |
| `rt_mode_request(target_mode)` | 异步请求切模式（可在按键扫描、串口命令或中断中调用） |
| `rt_mode_switch_pending()` | 查询是否有待执行的模式切换 |
| `rt_mode_process_switch()` | 在当前模式安全点执行切换；返回 `1` 时裸机循环必须 `break` 退出 |
| `rt_mode_current()` / `rt_mode_name(mode)` | 查询当前模式枚举 / 名称字符串 |

### 4.3 NoOS 底座：`rt_noos.h`

由 `rt_pm` 和 `rt_mode` 内部调用，客户应用通常无需直接操作：
- `rt_noos_set_bare_entry()` / `rt_noos_set_ble_idle_cb()` / `rt_noos_set_post_sleep_cb()`
- `rt_noos_has_pending_host_msg()` / `rt_noos_platform_maintenance()` / `rt_noos_enter_platform_sleep()`

### 4.4 应用与板级接口

- **`board.h`**：`board_init()`、`setup_peripherals()`、`board_cb_putc()`、`board_get_pm_ops()`
- **`esb_radio.h`**：`esb_radio_start()`、`esb_radio_stop()`、`esb_radio_send_test()`、`esb_radio_poll()`、`esb_radio_is_idle()`、`esb_radio_has_pending_evt()`、`esb_radio_lle_init_patch()`
- **`mode_24g.h`**：`mode_24g_register()`、`mode_24g_lowpower_enable()`、`mode_24g_lowpower_disable()`、`mode_24g_is_lowpower()`、`mode_24g_print_stats()`、`mode_24g_test_short_window()`
- **`mode_usb.h`**：`mode_usb_register()`
- **`mode_ble.h`**：`mode_ble_set_ready_cb()`、`mode_ble_register()`、`mode_ble_start_adv()`、`setup_profile()`

---

## 5. 客户应用开发接入指南

客户开发只需关注 **3 个文件**：`src/app/mode_24g.c`、`src/app/mode_usb.c` 和原厂保留的 `src/app_main.c`。

### 5.1 在 2.4G 模式中添加 `while(1)` 业务

编辑 [mode_24g.c](../src/app/mode_24g.c) 的 `mode_24g_run()` 和 `mode_24g_can_sleep()`：

```c
static uint8_t mode_24g_can_sleep(void)
{
    if (rt_mode_switch_pending() || uart_console_has_pending())
        return 0;
    if (s_tick_flag || esb_radio_has_pending_evt() || !esb_radio_is_idle())
        return 0;
    /* 加入客户业务繁忙条件：有未处理按键/传感器事件时返回 0 */
    if (user_has_pending_event())
        return 0;
    return 1;
}

static void mode_24g_run(void)
{
    while (rt_mode_current() == RT_MODE_24G)
    {
        /* 1. 客户实时业务 */
        keyboard_scan();
        mouse_scan();
        user_event_process();
        app_main_loop();
        esb_radio_poll();

        /* 2. 模式切换优先响应 */
        if (rt_mode_switch_pending())
        {
            if (rt_mode_process_switch())
                break;
            continue;
        }

        /* 3. 周期业务 */
        mode_24g_handle_tick();

        /* 4. 空闲时交给框架自动做 WFI 或 Deep Sleep */
        if (!mode_24g_can_sleep())
            continue;
        if (rt_pm_24g_idle(s_lowpower, s_next_deadline_us, s_timer_armed, mode_24g_can_sleep))
            break;
    }
}
```

**控制“活跃 WFI”与“深睡”的切换**：
- **活跃阶段**：持有 `RT_PM_LOCK_USER_ACTIVE`、`s_lowpower = 0`，空闲自动走低频 WFI，微秒级响应中断。
- **超时进入深睡**：调用 `rt_pm_unlock(RT_PM_LOCK_USER_ACTIVE)`、`s_lowpower = 1`；若仅需 GPIO 唤醒，`s_timer_armed = 0`；若需定时唤醒，用 `platform_set_timer()` 设定定时回调并置 `s_timer_armed = 1`。
- **按键/事件唤醒后退出深睡**：重新 `rt_pm_lock(RT_PM_LOCK_USER_ACTIVE)`、`s_lowpower = 0` 并取消定时器。

### 5.2 在 USB 模式中添加 `while(1)` 业务

编辑 [mode_usb.c](../src/app/mode_usb.c) 的 `mode_usb_run()` 与 `mode_usb_can_wfi()`：

1. 在 `mode_usb_run()` 中直接调用外设扫描与 `bsp_usb_hid_*` 上报接口；
2. 在 `mode_usb_can_wfi()` 中补充 `if (user_has_usb_report()) return 0;`；
3. 主机进入 USB Suspend 满 2 秒后，框架自动调用 `rt_pm_wfi_usb()` 降频省电，同时保留 USB 48 MHz 时钟用于总线唤醒。

### 5.3 在原厂 `app_main.c` 中接入外设与唤醒源

`board.c` 已将 `rt_pm` 生命周期自动桥接到 [app_main.c](../src/app_main.c)：

| 回调函数 | 调用时机 | 建议填写内容 |
| :--- | :--- | :--- |
| `app_power_on_init()` / `app_hardware_init()` | 上电初始化 / 深睡被中止后撤销睡前准备 | 初始化 SPI/I2C/Sensor/按键矩阵/LED |
| `app_sys_sleep_prepare()` | 真正深睡前（IO Retention 锁存之前） | 关闭耗电外设、配置 GPIO 唤醒引脚 |
| `app_sys_wakeup_callback(reason)` | 唤醒解除 IO Retention 并恢复基础外设后 | `NORMAL` 时读取唤醒源、恢复外设并触发业务唤醒恢复 |
| `app_main_loop()` | 三个模式的空闲/轮询路径均会调用 | IAP 跳转二级 Boot、全局电池/模式拨码检测 |

### 5.4 模式切换方法

在任意按键扫描、拨码检测或串口命令中调用一行即可：

```c
rt_mode_request(RT_MODE_24G); // 或 RT_MODE_USB / RT_MODE_BLE
```

框架会在当前模式处于安全状态（`can_switch_out()` 返回 1）时自动执行 `old->exit()` → `new->enter()` → 切换运行入口。

---

## 6. 调试命令与验收方法

UART0 默认 `115200 8N1`，命令以 `\r\n` 结束：

| 命令 | 作用 |
| :--- | :--- |
| `h` / `?` | 打印帮助菜单 |
| `24g` | 切换到 2.4G 模式（默认活跃降频 WFI） |
| `usb` | 切换到 USB HID 模式（支持 Suspend 2 s 降频 WFI） |
| `lp` | 在 2.4G 模式下开启周期 Deep Sleep（每 500 ms 定时唤醒一次） |
| `stat` | 打印低功耗统计（`tick` / `delta` / `before` / `normal` / `abort` / `unprep` / `short_skip` / `locks`） |
| `short` | 验证 `<100` cycles（~3 ms）无定时器的短窗口保护不卡死 WFI |
| `ble` | 提示 BLE 热切换将在后续阶段接入 |

---

## 7. 开发注意事项（避坑清单）

1. **PM 锁必须严格成对**：每次 `rt_pm_lock()`（包括发送失败、超时、切模式退出分支）都必须对应 `rt_pm_unlock()`，否则芯片将永久无法进入 Deep Sleep（可通过 `stat` 查看 `locks=0x...` 定位泄漏位）。
2. **禁止在 `while(1)` 中写长阻塞延时**：避免使用 `delay_ms()` 死等，改用 `platform_get_us_time()` 非阻塞时间戳，确保切模式与 WFI/深睡及时响应。
3. **软重启必须使用 `platform_reset()`**：`2_platform_companion` 默认以 `launch_platform(7)` 开启了 Flash 4-SPI 连续读模式；直接调用裸 `NVIC_SystemReset()` 或 SWD `SYSRESETREQ` 不会先退出 Flash 连续读模式，可能导致重启后取指 HardFault。软件主动重启请统一使用 `platform_reset()`（内部会先调用 `FlashDisableContinuousMode()`），硬件复位请拉低 `nRESET` 引脚或重新上电。
4. **CMSIS-DAP 串口 DTR/RTS 提示**：板载调试器串口将 `DTR=1` 接至 `nRESET=LOW`、`RTS=1` 接至 `BOOT=HIGH`。使用串口助手连接时请关闭 DTR 和 RTS，避免打开串口时意外复位或进入 ROM Bootloader（`UartBurnStart920`）。
5. **当前实施阶段说明**：当前代码为 **Stage 1A 基线**（默认 `APP_STAGE1A_NO_RF = 1`，验证无射频纯 Platform 原位深睡链路）。真实 2.4G 深睡唤醒后的 LLE 所有权隔离补丁（Companion Patch[7]）将在 Stage 1B 接入；BLE 不复位热切换（含 `btstack_reset()` 与 ESB 内存生命周期）将在 Stage 5 接入。
