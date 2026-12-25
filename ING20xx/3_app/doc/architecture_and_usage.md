# ING20xx 多模裸机架构与开发指南

本文档面向基于 `ING20xx/3_app` 开发 BLE / 2.4G / USB 三模产品的工程师，介绍软件分层、运行机制、业务接入方式及开发注意事项。

工程运行于 ING20xx ROM Platform 的 NoOS（无 FreeRTOS）模式，配套 `1_secondary_bootloader_usb`（`0x02002000`）与 Platform Companion `v20.4.49+`（`0x02008000`），应用镜像起始地址为 `0x0200E000`。2.4G 与 USB 模式采用标准裸机 `while(1)` 主循环开发方式，同时复用 ROM Platform 原生的原位 Deep Sleep、普通 RAM 保持、32K 周期校准与 BLE 协议栈能力；原厂的 [app_main.c](../src/app_main.c)、`bsp/` 与 `IAP/` 保持原结构不变。

---

## 一、软件架构与运行路径

### 1.1 分层与目录结构

```mermaid
flowchart TD
    APP["业务层 src/app/<br/>main / board / mode_24g / mode_usb / mode_ble / esb_radio / uart_console"]
    VEND["原厂保留钩子<br/>src/app_main.c / bsp / IAP"]
    MODE["框架：异步模式调度<br/>src/framework/rt_mode"]
    PM["框架：统一电源管理<br/>src/framework/rt_pm"]
    NOOS["框架：NoOS 运行底座<br/>src/framework/rt_noos"]
    SDK["ING20xx ROM Platform + Companion v20.4.49+ + ESB_lib"]

    APP --> VEND
    APP --> MODE
    APP --> PM
    MODE --> PM
    MODE --> NOOS
    PM --> NOOS
    NOOS --> SDK
```

源码划分为框架底座与业务应用两层，保持严格单向依赖：

```text
ING20xx/3_app/src/
├── framework/                  # 框架层：只通过 API 与注册回调与上层交互，不包含外设逻辑
│   ├── rt_common.h             # 公共宏（_RAM_CODE_、日志宏、位操作）
│   ├── rt_noos.h / .c          # NoOS OS 驱动、BLE/裸机分流、Platform 维护与睡眠原语
│   ├── rt_pm.h / .c            # WFI/Deep Sleep 统一入口、sleep_allowed 回调、IO 保持配对
│   └── rt_mode.h / .c          # 三态异步模式切换机（IDLE / EXITING / ENTERING）
│
├── app/                        # 业务层：产品逻辑、模式主循环与板级配置
│   ├── main.c                  # 系统入口：绑定 Platform 回调表、板级与框架初始化、注册三模
│   ├── board.h / .c            # 时钟/DCDC/BOR/UART0 初始化，桥接 app_main.c 钩子
│   ├── mode_24g.h / .c         # 2.4G while(1) 主循环、周期发包、校准避让与低功耗入口
│   ├── mode_usb.h / .c         # USB while(1) 主循环与 Suspend 降频 WFI
│   ├── mode_ble.h / .c         # BLE Profile 与异步退出/进入流程
│   ├── esb_radio.h / .c        # ESB 收发封装、LLE 所有权与 FACT 切换、LL_DBG_FLAGS 隔离
│   ├── profile.h               # 兼容头（供 app_main.c / bsp / IAP 编译）
│   └── uart_console.h / .c     # 串口调试命令行（量产可直接移除）
│
├── app_main.h / .c             # 原厂应用钩子
├── bsp/                        # USB HID / Timer 驱动
└── IAP/                        # 二级 Boot 升级接口
```

`src/framework/` 不反向包含任何业务或板级头文件，对上层通知统一通过启动阶段注册的回调结构体（`rt_pm_board_ops_t`、`rt_mode_ops_t`）和回调函数（`rt_pm_set_user_sleep_allowed_cb`）完成。

### 1.2 启动与三模调度

上电后依次经由 Secondary Bootloader、Platform Companion 与 ROM Platform 进入 `app_main()`，完成时钟、外设与回调表配置后返回 `os_impl_get_driver()`。`noos_start()` 启动 Controller 与 Host，收到 `HCI_STATE_WORKING` 后触发 `on_bt_stack_ready()`，注册 BLE / 2.4G / USB 三种模式并启动初始模式（默认 2.4G）。

```mermaid
flowchart TD
    BOOT["Secondary Boot (0x02002000) → Companion (0x02008000) → app_main (0x0200E000)"]
    BOOT --> RDY["Host 就绪 (HCI_STATE_WORKING) → 注册三模并启动 2.4G"]
    RDY --> DISPATCH{"rt_noos queue_recv_msg()"}

    DISPATCH -->|"BLE 模式 (g_bare_entry 为空)"| BLE1["1. platform_controller_run() 优先调度"]
    BLE1 --> BLE2["2. 消费 Host 消息队列"]
    BLE2 --> BLE3["3. 队列空 → mode_ble_idle() → rt_pm_ble_idle()"]
    BLE3 --> DISPATCH

    DISPATCH -->|"2.4G / USB 模式 (g_bare_entry 非空)"| BARE0{"Host 队列有消息?"}
    BARE0 -->|"有"| DRAIN["先消费 1 条 Host 消息"]
    DRAIN --> DISPATCH
    BARE0 -->|"无"| BARE1["进入 mode_24g_run() / mode_usb_run() while(1)"]
    BARE1 -->|"切模式或需排空 Host"| DISPATCH
```

调度设计遵循两条原则：

1. **BLE 模式下 Controller 优先级高于 Host**。`queue_recv_msg()` 每次先执行 `platform_controller_run()`，再处理 Host 消息队列，与 FreeRTOS 架构下 Controller 高优先级、Host 低优先级保持一致。
2. **2.4G / USB 业务由 `while(1)` 主循环直接驱动**。扫描、状态机和收发轮询在裸机循环中直接执行，无需消息队列调度；2.4G 仅在空闲进入 `rt_pm_24g_idle()` 时执行一次 Controller 维护，以驱动 `platform_set_timer()` 回调与低功耗状态机。

---

## 二、低功耗设计

低功耗决策分为两步：主循环决定本轮是否进入低功耗，`sleep_allowed` 回调决定进入 WFI 还是 Deep Sleep。

### 2.1 应用主循环控制进入时机

应用在主循环中决定本轮是否调用低功耗入口。在极限高频轮询（如 4 kHz / 8 kHz 鼠标活跃回报期），或存在不能在 WFI 期间挂起的同步外设操作时，主循环直接 `continue` 跳过低功耗入口。

对于控制台 UART0，其工作时钟来自 24 MHz 晶振（独立于 PLL），进入 WFI 后 FIFO 中尚未发完的字节仍可正常发送；真正进入 Deep Sleep 时，由 `board_before_sleep()` 在锁存 IO Retention 前等待 TX FIFO 发送完成，主循环无需单独判忙。

### 2.2 `sleep_allowed` 控制 WFI 与 Deep Sleep

2.4G 与 BLE 共享同一条 Platform 睡眠链。每次进入低功耗入口都会依次执行 Controller 维护与 ROM 睡眠评估，使 `platform_set_timer()` 定时回调和 32K 周期校准在活跃态与低功耗态下均持续生效；具体进入 Deep Sleep 还是退化为降频 WFI，由模式查询回调、用户 `sleep_allowed` 回调与 ROM `sysPreSleepProcessing()` 共同判定：

```mermaid
flowchart LR
    CALL["进入低功耗<br/>rt_pm_24g_idle / rt_pm_ble_idle"] --> MAINT["Controller 维护 + pre_suppress"]
    MAINT --> GATE{"cycles == 0?"}
    GATE -->|"是"| SKIP["直接返回，跳过本次睡眠"]
    GATE -->|"否"| ROM["ROM sysPreSleepProcessing()"]
    ROM -->|"模式与用户允许、时间够、无校准"| DS["原位 Deep Sleep<br/>32-bit AON1_SLEEP_TIME 定时 / GPIO 唤醒"]
    ROM -->|"活跃态 / LLE 忙 / 用户返回 0 / 短窗口 / 校准中"| WFI["自动退化 sys_wfi_proc()<br/>降频 WFI + 私有 SysTick 兜底唤醒"]
```

这一机制依托两个底层特性：

- **LLE 具备独立时钟域**。2.4G 或 BLE 处于射频收发期间，MCU 降频进入 WFI 不会影响空中时序与 CRC；LLE 忙时仅禁止 Deep Sleep、允许进入 WFI，收发完成中断会立即唤醒 CPU。
- **SysTick 由 Platform 私有管理**。Companion `v20.4.49+` 的 `platform_sleep_timer` 在关中断进入 `platform_pre_sleep_processing()` 时自动借用 SysTick 作为 WFI 兜底唤醒定时器，退出睡眠前自动恢复并清除挂起位，确保短窗口和 32K 校准期间的 WFI 准时唤醒。

### 2.3 各模式 WFI 时钟策略

| 模式 | 进入接口 | 降频动作 | 唤醒恢复方式 |
| :--- | :--- | :--- | :--- |
| **BLE / 2.4G** | `rt_pm_ble_idle()` / `rt_pm_24g_idle()` | ROM 回调 `rt_pm_idle_proc()`，将 PLL 输出分频设为 63（~6.1 MHz） | 写回进入 WFI 前保存的 PLL 寄存器原值 |
| **USB Suspend（>= 2 s）** | `rt_pm_wfi_usb()` | 保持 PLL 不变以维持 USB 48 MHz 时钟，仅将 HCLK/Flash 降至 `PLL_DIV_15` | 写回进入 WFI 前保存的 HCLK/Flash 分频原值 |

---

## 三、2.4G 原位深睡与硬件隔离机制

2.4G 与 BLE 共用芯片 LLE 硬件，深睡唤醒与模式切换时的硬件隔离由三部分协同保证：

1. **LLE 所有权隔离（Companion `Patch[7]`）**。进入 2.4G 时调用 `platform_lle_set_owner(PLATFORM_LLE_OWNER_EXT_24G)`。深睡唤醒后发生 `CACT -> FACT` 电源域切换时，`POW_CS_IRQHandler` 补丁识别当前所有者为 2.4G，跳过 ROM BLE 的 `LLE_GLB_CTRL`/`LLE_INT_MASK` 重写与 `bleIpOnActivated()` 流程，仅完成电源域与共享内存桥切换。
2. **双重中断屏蔽（`LL_DBG_FLAGS` + ESB 向量拦截）**。进入 2.4G 前调用 `platform_config(PLATFORM_CFG_LL_DBG_FLAGS, 32)` 开启 ROM 原生 `DBG_FLAG_ISOLATED`，屏蔽 `LLEFUN_IRQHandler` 中的 `RXPKT / EVENT / ERR`；同时 `ing_esb_920.c` 在深睡唤醒后的恢复窗口内拦截 `IRQ_LLE_FUN / IRQ_LLE_ERR / IRQ_LLE_AES`。退出 2.4G 时显式恢复 `0x10`。
3. **按需 `CACT -> FACT` 恢复与 32K 校准避让**。芯片从 Deep Sleep 唤醒后处于 `CPU_ACTIVE (CACT)`，不可直接读写 LLE 寄存器。`board_after_wakeup()` 仅置位 `esb_need_restore = 1`；待实际发包时，`esb_radio_restore_if_needed()` 调用 `platform_lle_acquire_fact()` 切至 `FULL_ACTIVE (FACT)` 并确认无 32K 校准后，再执行 `ingesb_lle_init()`。若遇约 33 ms 的 32K 校准窗口，接口返回 `PLATFORM_LLE_ERR_BUSY`，上层标记 `s_tx_deferred` 并以 ~6 ms 短 WFI 避让重试。

---

## 四、业务接入指南

产品业务逻辑主要写在 `src/app/mode_24g.c`、`src/app/mode_usb.c` 与原厂保留的 `src/app_main.c` 中。

### 4.1 2.4G `while(1)` 主循环接入

在 [mode_24g.c](../src/app/mode_24g.c) 的 `mode_24g_can_idle()` 与 `mode_24g_run()` 中添加业务：

```c
/* 检查需主循环立即处理的待决事件；ESB 收发期间无需返回 0 */
static uint8_t mode_24g_can_idle(void)
{
    if (rt_mode_is_switching() || uart_console_has_pending() ||
        s_tick_flag || esb_radio_has_pending_evt() ||
        user_has_pending_event())
    {
        return 0;
    }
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

        /* 2. 模式切换优先处理 */
        if (rt_mode_is_switching())
        {
            if (rt_mode_process_switch())
                break;
            continue;
        }

        /* 3. 定时业务与 32K 校准避让重发 */
        mode_24g_handle_tick();

        /* 4. 统一低功耗入口（WFI 或 Deep Sleep 由 mode + user sleep_allowed 决定） */
        if (user_periph_is_busy() || !mode_24g_can_idle())
            continue;

        uint32_t max_cycles = s_tx_deferred ? LP_DEFER_WFI_CYCLES : RT_PM_SLEEP_FOREVER;
        if (rt_pm_24g_idle(max_cycles, mode_24g_can_idle))
            break; /* 有待处理 Host 消息时让出一次循环 */
    }
}
```

`max_cycles` 参数说明：

- 依赖 `platform_set_timer()` 或 GPIO 唤醒时，直接传入常量 `RT_PM_SLEEP_FOREVER`（`(uint32_t)-1`）。深睡使用 32 位硬件计数器 `AON1_SLEEP_TIME`，单次深睡时长不受 24-bit SysTick（512 s）限制。
- 需要为本次睡眠指定有限上限时（如 `s_tx_deferred` 传 `200u` 对应 ~6 ms，或应用自管微秒超时），可使用无除法定点函数 `rt_pm_us_to_cycles(us)` 换算（单条 `UMULL`，耗时约 3~5 周期）。

### 4.2 注册业务层 `sleep_allowed` 回调

若业务需要在 BLE 或 2.4G 模式下根据状态（如按键消抖、LED 呼吸灯、采样倒计时）临时禁止深睡、仅允许降频 WFI，在初始化阶段注册回调即可：

```c
_RAM_CODE_ static uint8_t app_sleep_allowed(void)
{
    if (key_debounce_active() || led_pwm_running())
        return 0; /* 禁止深睡，ROM 自动退化为降频 WFI */
    return 1;     /* 允许深睡（仍需同时满足当前模式与 LLE 空闲） */
}

/* 在初始化阶段注册一次 */
rt_pm_set_user_sleep_allowed_cb(app_sleep_allowed);
```

该回调由 ROM 在 `PRIMASK = 1` 下调用，要求无阻塞、快速返回，建议放置于 `_RAM_CODE_`。

### 4.3 32K 时钟校准

32K RC 时钟校准支持两种使用方式：

1. **Platform 自动周期校准（默认）**。ROM 在 `platform_os_idle_resumed_hook()` 中默认每 2 小时自动触发一次异步校准，可通过 `platform_config(PLATFORM_CFG_RT_CLK_CALI_PERIOD, seconds)` 调整周期。若设备长期纯 GPIO 待机且希望按周期补校准，可配置一个低频 `platform_set_timer()` 定时唤醒。
2. **应用在空闲窗口手动校准**。确认 2.4G ESB 处于 IDLE 时调用 `platform_calibrate_rt_clk()`（耗时约 33 ms），完成后自动顺延下一次自动校准时间。若希望完全由应用控制校准时机、避免 ROM 在非预期窗口触发自动校准，可将 `PLATFORM_CFG_RT_CLK_CALI_PERIOD` 设为最大值 `65535`（约 18.2 小时）。

### 4.4 USB 模式、`app_main.c` 钩子与模式切换

- **USB 模式**（[mode_usb.c](../src/app/mode_usb.c)）：在 `mode_usb_run()` 中调用外设扫描与 `bsp_usb_hid_*` 上报接口，在 `mode_usb_can_wfi()` 中补充业务未决判断。主机 Suspend 满 2 秒后进入 `rt_pm_wfi_usb()` 降频省电。
- **原厂钩子**（[app_main.c](../src/app_main.c)）：`board.c` 将电源生命周期桥接至原厂钩子——`app_power_on_init()` / `app_hardware_init()` 用于外设初始化与深睡中止恢复，`app_sys_sleep_prepare()` 在 IO Retention 锁存前关闭外设并配置 GPIO 唤醒引脚，`app_sys_wakeup_callback(reason)` 在解除 IO Retention 后读取唤醒源并恢复外设。
- **模式切换**：在按键、拨码或命令处理中调用 `rt_mode_request(RT_MODE_24G / RT_MODE_USB / RT_MODE_BLE)`，框架会在当前模式 `can_switch_out()` 允许的安全点异步完成 `EXITING -> ENTERING -> IDLE` 切换。

### 4.5 深睡与唤醒 IO 保持配对机制

`rt_pm.c` 通过 `s_sleep_prepared` 跟踪是否执行过睡前准备，与 `PLATFORM_CFG_ALWAYS_CALL_WAKEUP` 配合保证 IO Retention 严格配对释放：

| 唤醒场景 | 框架执行动作 |
| :--- | :--- |
| 正常深睡并唤醒 (`NORMAL`) | 解除 Group A/B IO Retention → 标记 ESB 待按需恢复 LLE → `setup_peripherals()` → `app_sys_wakeup_callback(NORMAL)` |
| 已执行睡前准备但深睡被中止 (`ABORTED`) | 解除 Group A/B IO Retention → `app_hardware_init()` → `app_sys_wakeup_callback(ABORTED)` |
| 未执行睡前准备即返回唤醒回调 | 仅累加 `aborted_unprepared_cnt`，不触碰 IO 或外设 |

---

## 五、核心接口速查

各头文件均含英文 Doxygen 注释，常用对外接口汇总如下：

| 模块 | 关键接口 | 职责 |
| :--- | :--- | :--- |
| `rt_pm.h` | `rt_pm_init(ops)` | 绑定板级 `before_sleep` / `after_wakeup` 回调 |
| `rt_pm.h` | `rt_pm_set_user_sleep_allowed_cb(cb)` | 注册应用层 WFI vs Deep Sleep 选择回调 |
| `rt_pm.h` | `rt_pm_24g_idle(max_cycles, can_sleep)` | 2.4G 主循环空闲统一入口（Controller 维护 + WFI / Deep Sleep） |
| `rt_pm.h` | `rt_pm_ble_idle()` | BLE 空闲统一睡眠入口 |
| `rt_pm.h` | `rt_pm_wfi_usb(can_wfi)` | USB Suspend 保 48 MHz 分频 WFI |
| `rt_pm.h` | `RT_PM_SLEEP_FOREVER` / `rt_pm_us_to_cycles(us)` | 无限期深睡常量 / 零除法微秒转 32K 周期 |
| `rt_mode.h` | `rt_mode_init()` / `rt_mode_register()` / `rt_mode_start()` | 初始化、注册三模描述符并启动初始模式 |
| `rt_mode.h` | `rt_mode_request()` / `rt_mode_is_switching()` / `rt_mode_process_switch()` | 异步请求、查询与推进模式切换（返回 1 时裸机循环必须 `break`） |
| `esb_radio.h` | `esb_radio_start()` / `esb_radio_stop()` / `esb_radio_send_test()` / `esb_radio_poll()` | ESB 启停（含 FACT、LLE 所有权、`LL_DBG_FLAGS`）与收发轮询 |
| `board.h` | `board_init()` / `setup_peripherals()` / `board_get_pm_ops()` | 板级初始化与睡前/唤醒硬件钩子（含睡前 UART 排空） |

---

## 六、开发注意事项

1. **严禁读写 SysTick 寄存器**
   NoOS 下（Companion `v20.4.49+`），SysTick 由 Platform 内部的 `platform_sleep_timer` 独占管理。应用自行开启或修改 `SysTick->CTRL/LOAD/VAL` 会破坏 WFI 与 32K 校准期间的定时唤醒兜底。定时需求请统一使用 `platform_get_us_time()`、`platform_set_timer()` 或片上通用 Timer。
2. **睡前外设排空与 IO Retention 须放在 `BEFORE_DEEP_SLEEP`**
   `query_deep_sleep_allowed` 返回允许后，ROM 仍可能因 `bleBusy` 或睡眠窗口不足改走 WFI，因此外设排空（如 UART0 TX 等待发完）和 `GIO_EnableRetention` 应统一放在 `PLATFORM_CB_EVT_BEFORE_DEEP_SLEEP`（`board_before_sleep()`）中，确保锁存与解除严格配对。对于耗时较长、不适合在关中断睡前回调内等待且完成后无唤醒中断的轮询外设，应在主循环中跳过低功耗入口，避免以 `sleep_allowed = 0` 退化进长周期 WFI。
3. **切勿将 `PLATFORM_CFG_RT_CLK_CALI_PERIOD` 设为 `0`**
   ROM 判定条件为 `now > nextCaliTime`，更新方式为 `nextCaliTime = now + caliPeriod`。传 `0` 会导致每秒反复触发校准，拉高功耗并打断 2.4G 发包。如需降低自动校准频率，应填入较大周期值（最大 `65535` 秒）。
4. **切出 2.4G 必须显式恢复 `PLATFORM_CFG_LL_DBG_FLAGS`**
   2.4G 模式调用 `platform_config(PLATFORM_CFG_LL_DBG_FLAGS, 32)` 开启 `DBG_FLAG_ISOLATED`。ROM 的 `btstack_reset()` / `lldInit()` 不会清零 `lldEnv.dbgFlags`，且该接口为覆盖写入。退出 2.4G 时必须恢复 BLE 所需标志（默认 `0x10`），否则 BLE 将收不到 `LLEFUN` 的收包与事件中断。
5. **深睡唤醒后须先切至 `FULL_ACTIVE (FACT)` 再配置 LLE**
   ING20 从 Deep Sleep 醒来默认处于 `CPU_ACTIVE (CACT)`，共享内存桥在 SYS 侧。直接调用 `ingesb_lle_init()` 或访问 LLE 寄存器会异常，必须先通过 `platform_lle_acquire_fact()` 切至 `FACT` 并确认无校准后再初始化。
6. **软重启必须调用 `platform_reset()`，勿用裸 `NVIC_SystemReset()`**
   `2_platform_companion` 默认以 `launch_platform(7)` 开启 Flash 4-SPI 连续读模式。直接调用 `NVIC_SystemReset()` 或通过 SWD 发 `SYSRESETREQ` 不会退出连续读模式，重启后 ROM 取指会触发 `IACCVIOL` HardFault。软件重启统一走 `platform_reset()`（内部先退出连续读模式），硬件复位请拉低 `nRESET` 或重新上电。
7. **不建议在主循环中使用长阻塞延时 `delay_ms()`**
   长阻塞延时既会拖慢模式切换与射频轮询，也会阻碍系统进入 WFI/Deep Sleep。建议基于 `platform_get_us_time()` 做非阻塞差值判断。
8. **深睡状态下的调试与唤醒**
   芯片处于 Deep Sleep 时 SWD 无响应且 UART0 已掉电。重新烧录需先进入 Boot 模式；若调试期间需要通过串口唤醒深睡，需在 `app_sys_sleep_prepare()` 中将 UART0 RX 配置为 GPIO 唤醒源。

---

## 七、调试命令

UART0 默认 `115200 8N1`，命令以 `\r\n` 结束：

| 命令 | 说明 |
| :--- | :--- |
| `h` / `?` | 打印帮助菜单 |
| `24g` / `usb` / `ble` | 切换至 2.4G / USB / BLE 模式 |
| `lp` / `lp0` | 开启或关闭 2.4G 500 ms 周期 ESB 发包 + 原位 Deep Sleep |
| `cali [sec]` | 调整 32K 周期校准间隔（默认 10 s，最小 2 s） |
| `stat` | 打印低功耗计数（`tick` / `defer` / `delta` / `before` / `normal` / `abort` / `unprep` / `skip` / `mode`） |
| `short` | 验证 `< 100` cycles（~2 ms）短窗口 WFI 路径 |
