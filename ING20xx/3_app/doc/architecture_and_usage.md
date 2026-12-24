# ING20xx 多模裸机架构与开发指南

面向基于 `ING20xx/3_app` 开发三模（BLE / 2.4G / USB）产品的工程师。工程在 ING20xx ROM Platform 上运行无 FreeRTOS 的 NoOS 底座，配套 `1_secondary_bootloader_usb`（`0x02002000`）与 Platform Companion `v20.4.49+`（`0x02008000`），应用镜像位于 `0x0200E000`。

这套方案让 2.4G 与 USB 回归传统单片机的 `while(1)` 主循环开发方式，同时保留 ROM Platform 原生的原位 Deep Sleep、普通 RAM 保持、32K 周期校准与 BLE 协议栈能力。原厂的 [app_main.c](../src/app_main.c)、`bsp/` 与 `IAP/` 保持原样，不需要重写底层电源管理系统。

---

## 一、架构全貌与分层边界

### 1.1 代码目录与单向依赖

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

目录按“底座不动、业务自写”的原则拆成两层：

```text
ING20xx/3_app/src/
├── framework/                  # 原厂底座：仅通过 API 和回调与上层交互，不含外设逻辑
│   ├── rt_common.h             # 公共宏（_RAM_CODE_、日志宏、位操作）
│   ├── rt_noos.h / .c          # NoOS OS 驱动、BLE/裸机分流、Platform 维护与睡眠原语
│   ├── rt_pm.h / .c            # WFI/Deep Sleep 统一入口、用户 sleep_allowed 回调、IO 保持配对
│   └── rt_mode.h / .c          # 三态异步模式切换机（IDLE / EXITING / ENTERING）
│
├── app/                        # 业务层：产品逻辑、模式主循环与外设初始化
│   ├── main.c                  # 入口：绑定 Platform 回调表、板级与框架初始化、注册三模
│   ├── board.h / .c            # 时钟/DCDC/BOR/UART0 初始化，桥接 app_main.c 回调
│   ├── mode_24g.h / .c         # 2.4G while(1) 主循环、周期发包、校准避让与低功耗入口
│   ├── mode_usb.h / .c         # USB while(1) 主循环与 Suspend 降频 WFI
│   ├── mode_ble.h / .c         # BLE Profile 与异步退出/进入流程
│   ├── esb_radio.h / .c        # ESB 收发封装、LLE 所有权与 FACT 切换、LL_DBG_FLAGS 隔离
│   ├── profile.h               # 兼容头（供原厂 app_main.c / bsp / IAP 编译）
│   └── uart_console.h / .c     # 串口调试命令行（量产可直接移除）
│
├── app_main.h / .c             # 原厂应用钩子（原封保留）
├── bsp/                        # USB HID / Timer 驱动（原封保留）
└── IAP/                        # 二级 Boot 升级接口（原封保留）
```

底层 `framework/` 绝不反向包含任何业务或外设头文件。需要回调上层时，一律走启动阶段注册的接口结构体（`rt_pm_board_ops_t`、`rt_mode_ops_t`）或回调函数（`rt_pm_set_user_sleep_allowed_cb`）。

### 1.2 启动与三模运行路径

芯片上电后依次经过 Secondary Bootloader、Platform Companion 与 ROM Platform，进入 `app_main()` 完成时钟、外设与回调表初始化，返回 `os_impl_get_driver()` 接管 OS 驱动。`noos_start()` 启动 Controller 与 Host，待收到 `HCI_STATE_WORKING` 后触发 `on_bt_stack_ready()`，注册 BLE / 2.4G / USB 三种模式并切入初始模式（默认 2.4G）。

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

这套调度顺序保证了两条硬约束：

1. **BLE 模式下 Controller 优先级高于 Host**。`queue_recv_msg()` 每次先执行 `platform_controller_run()`，再处理 Host 队列，与原厂 FreeRTOS 版本（Controller High / Host Low）一致。
2. **2.4G / USB 活跃期不受协议栈打扰**。只要未进入 2.4G 低功耗维护窗口，CPU 停留在裸机 `while(1)` 内，不调用 `platform_controller_run()`，收发实时性由主循环和硬件中断直接掌控。

---

## 二、低功耗模型

低功耗管理去除了锁位图（`s_pm_locks`）和框架层外设检测，整个决策分为边界清晰的两步。

### 2.1 第一步：应用主循环决定“本轮进不进低功耗”

框架不知道板子上挂了哪些外设。凡是**工作完成后不产生唤醒中断**的外设（例如正在发最后几个字节的轮询 UART TX、阻塞式 SPI/I2C、Flash 擦写），应用在调用低功耗函数前先自检，忙就直接 `continue`，把当前迭代继续跑完。

在 2.4G 与 BLE 的参考实现里，串口发送状态由应用层自己调 `board_uart_is_idle()` 判断；如果业务侧还有传感器 DMA 或按键扫描未结束，同样在这一行直接拦住。

### 2.2 第二步：`sleep_allowed` 决定“进 WFI 还是 Deep Sleep”

确认进入低功耗后，框架不再把 WFI 和 Deep Sleep 拆成两套平行的判定逻辑，统一交给 ROM 的 `sysPreSleepProcessing()` 处理：

```mermaid
flowchart LR
    CALL["进入低功耗"] --> MODE{"2.4G 活跃态<br/>deep_sleep_en == 0?"}
    MODE -->|"是"| FASTWFI["rt_pm_wfi_rf()<br/>降 PLL 频 WFI，零 Controller 开销"]
    MODE -->|"否"| MAINT["Controller 维护 + pre_suppress"]
    MAINT --> GATE{"cycles == 0?"}
    GATE -->|"是"| SKIP["直接返回，防止 512s 兜底卡死"]
    GATE -->|"否"| ROM["ROM sysPreSleepProcessing()"]
    ROM -->|"模式与用户允许、时间够、无校准"| DS["原位 Deep Sleep<br/>32-bit AON1_SLEEP_TIME 定时 / GPIO 唤醒"]
    ROM -->|"LLE 忙 / 用户返回 0 / 短窗口 / 校准中"| WFI["自动退化 sys_wfi_proc()<br/>降频 WFI + 私有 SysTick 兜底唤醒"]
```

这一设计依托两个底层事实：

- **LLE 具备独立时钟域**。2.4G 或 BLE 正在射频收发时，MCU 降频进入 WFI 不会影响空中时序与 CRC，因此 LLE 忙只需禁止 Deep Sleep，无需阻止 WFI，收发完成中断会立刻把 CPU 叫醒。
- **SysTick 由 Platform 私有接管**。Companion `v20.4.49+` 的 `platform_sleep_timer` 在关中断进入 `platform_pre_sleep_processing()` 时自动借用 SysTick 作为 WFI 兜底定时器，出睡前自动关闭并清挂起位。即使 32K 校准进行中或处于 `< 3.8 ms` 短窗口，WFI 也能准时醒来。

### 2.3 三种模式的 WFI 差异

| 模式 | 进入方式 | 时钟降频动作 | 唤醒后恢复方式 |
| :--- | :--- | :--- | :--- |
| **BLE / 2.4G 低功耗态** | `rt_pm_ble_idle()` / `rt_pm_24g_idle(1, ...)` | ROM 回调 `rt_pm_idle_proc()`，将 PLL 输出分频设为 63（~6.1 MHz） | 写回进 WFI 前保存的 PLL 寄存器原值 |
| **2.4G 高频活跃态** | `rt_pm_24g_idle(0, ...)` 或 `rt_pm_wfi_rf()` | 同上，但不执行 Controller 维护与睡眠链 | 写回进 WFI 前保存的 PLL 寄存器原值 |
| **USB Suspend（>= 2 s）** | `rt_pm_wfi_usb()` | 保持 PLL 384 MHz（保证 USB 48 MHz 不断），仅将 HCLK/Flash 降至 `PLL_DIV_15` | 写回进 WFI 前保存的 HCLK/Flash 分频原值 |

---

## 三、2.4G 原位深睡的底层隔离机制

在 BLE ROM Platform 上跑 2.4G 原位深睡，真正容易出问题的地方在“醒来之后谁控制 LLE”。当前方案通过三道配合机制把冲突彻底隔开：

1. **LLE 所有权隔离（Companion `Patch[7]`）**。进入 2.4G 时调用 `platform_lle_set_owner(PLATFORM_LLE_OWNER_EXT_24G)`。深睡唤醒后若发生 `CACT -> FACT` 电源域切换，补丁版的 `POW_CS_IRQHandler` 检测到所有者是 2.4G，跳过 ROM BLE 的 `LLE_GLB_CTRL`/`LLE_INT_MASK` 重写与 `bleIpOnActivated()` 流程，仅完成电源域和共享内存桥的底层切换。
2. **双保险中断屏蔽（`LL_DBG_FLAGS` + ESB 向量拦截）**。进入 2.4G 前调用 `platform_config(PLATFORM_CFG_LL_DBG_FLAGS, 32)` 开启 ROM 原生 `DBG_FLAG_ISOLATED`，屏蔽 `LLEFUN_IRQHandler` 的 `RXPKT/EVENT/ERR`；同时 `ing_esb_920.c` 在深睡唤醒后的恢复窗口内拦截 `IRQ_LLE_FUN / IRQ_LLE_ERR / IRQ_LLE_AES`。退出 2.4G 时恢复 `0x10`（`btstack_reset()` 不会清此标志，必须显式恢复）。
3. **按需 `CACT -> FACT` 恢复与 32K 校准避让**。芯片从 Deep Sleep 唤醒时处于 `CPU_ACTIVE (CACT)`，此时不可直接读写 LLE 寄存器。`board_after_wakeup()` 仅置位 `esb_need_restore = 1`；等到真正需要发包时，`esb_radio_restore_if_needed()` 调用 `platform_lle_acquire_fact()` 切到 `FULL_ACTIVE (FACT)` 并确认无 32K 校准后，再执行 `ingesb_lle_init()`。若正好撞上约 33 ms 的 32K 校准，返回 `PLATFORM_LLE_ERR_BUSY`，由上层标记 `s_tx_deferred` 走 ~6 ms 短 WFI 避让重试，不丢包、不死等。

---

## 四、业务接入指南

客户开发聚焦三个位置：`src/app/mode_24g.c`、`src/app/mode_usb.c` 与原厂保留的 `src/app_main.c`。

### 4.1 在 2.4G `while(1)` 中接入业务与低功耗

编辑 [mode_24g.c](../src/app/mode_24g.c) 的 `mode_24g_can_idle()` 和 `mode_24g_run()`：

```c
/* 仅放“需要主循环立刻处理”的事件；ESB 正在收发不需要在这里返回 0 */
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

        /* 3. 定时业务 / 校准避让重发 */
        mode_24g_handle_tick();

        /* 4. 外设忙自检 + 统一低功耗入口 */
        if (!board_uart_is_idle() || user_periph_is_busy() || !mode_24g_can_idle())
            continue;

        uint32_t max_cycles = s_tx_deferred ? LP_DEFER_WFI_CYCLES : RT_PM_SLEEP_FOREVER;
        if (rt_pm_24g_idle(s_lowpower, max_cycles, mode_24g_can_idle))
            break; /* 有待处理的 Host 消息时让出一次循环 */
    }
}
```

关于 `max_cycles` 的取值：

- 使用 `platform_set_timer()` 或纯 GPIO 唤醒时，直接传常量 `RT_PM_SLEEP_FOREVER`（`(uint32_t)-1`）。ROM 深睡硬件计数器 `AON1_SLEEP_TIME` 为 32 位，单次深睡不受 60 s 或 512 s 限制，且省去运行期换算开销。
- 只有在 `s_tx_deferred` 避让校准（传常量 `200u`，约 6 ms）或客户不使用 `platform_set_timer()`、需要自己限定本次最长睡眠微秒数时，才传有限值，可通过无除法定点宏 `rt_pm_us_to_cycles(us)` 换算（单条 `UMULL`，3~5 个时钟周期）。

### 4.2 注册业务层 `sleep_allowed` 回调

业务在 BLE 或 2.4G 低功耗模式下，若想在按键消抖、LED 呼吸灯、传感器采样倒计时期间临时禁深睡、仅允许 WFI，在初始化阶段注册回调即可，无需改动框架或模式文件：

```c
_RAM_CODE_ static uint8_t app_sleep_allowed(void)
{
    if (key_debounce_active() || led_pwm_running())
        return 0; /* 禁止深睡，ROM 自动退化为降频 WFI */
    return 1;     /* 允许深睡（仍需同时满足当前模式与 LLE 空闲） */
}

/* 在初始化流程中注册一次 */
rt_pm_set_user_sleep_allowed_cb(app_sleep_allowed);
```

该回调在 `PRIMASK = 1` 下由 ROM 调用，要求无阻塞、尽快返回，建议加 `_RAM_CODE_` 修饰。

### 4.3 32K 时钟校准策略

32K RC 时钟校准支持两种工作方式，按产品需求二选一：

1. **沿用 Platform 自动校准（默认）**。ROM 在 `platform_os_idle_resumed_hook()` 中默认每 2 小时自动触发一次异步校准，可用 `platform_config(PLATFORM_CFG_RT_CLK_CALI_PERIOD, seconds)` 调整周期。如果产品长期纯 GPIO 待机、希望中途按周期补校准，挂一个低频 `platform_set_timer()` 定时唤醒一次即可。
2. **由应用在空闲时机手动校准**。在确认 2.4G ESB 处于 IDLE 时调用 `platform_calibrate_rt_clk()`（阻塞约 33 ms），调用完成后 ROM 会自动顺延下一次自动校准时间。若希望完全由应用把控校准时机、避免 ROM 插队，可将 `PLATFORM_CFG_RT_CLK_CALI_PERIOD` 设为最大值 `65535`（约 18.2 小时）。

### 4.4 在 USB 模式与 `app_main.c` 中接入外设

- **USB 模式**（[mode_usb.c](../src/app/mode_usb.c)）：在 `mode_usb_run()` 中直接调用外设扫描与 `bsp_usb_hid_*` 上报；在 `mode_usb_can_wfi()` 中补充业务未决判断。主机 Suspend 满 2 秒后自动调用 `rt_pm_wfi_usb()` 降频省电。
- **原厂钩子**（[app_main.c](../src/app_main.c)）：`board.c` 已自动桥接生命周期——`app_power_on_init()` / `app_hardware_init()` 负责外设初始化与深睡中止恢复，`app_sys_sleep_prepare()` 在 IO Retention 锁存前关外设、配 GPIO 唤醒引脚，`app_sys_wakeup_callback(reason)` 在解除 IO Retention 后读取唤醒源并恢复外设。
- **发起模式切换**：在按键、拨码或命令处理中调用 `rt_mode_request(RT_MODE_24G / RT_MODE_USB / RT_MODE_BLE)`，框架会在 `can_switch_out()` 允许的安全点异步推进切换。

### 4.5 深睡唤醒 IO 配对保护

`rt_pm.c` 使用 `s_sleep_prepared` 跟踪是否真正执行过睡前准备，避免开启 `PLATFORM_CFG_ALWAYS_CALL_WAKEUP` 后误操作外设：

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
| `rt_pm.h` | `rt_pm_24g_idle(en, max_cycles, can_sleep)` | 2.4G 主循环空闲统一入口（活跃 WFI / 低功耗深睡） |
| `rt_pm.h` | `rt_pm_ble_idle()` | BLE 空闲统一睡眠入口 |
| `rt_pm.h` | `rt_pm_wfi_rf(can_wfi)` / `rt_pm_wfi_usb(can_wfi)` | 无线降 PLL WFI / USB 保 48 MHz 分频 WFI |
| `rt_pm.h` | `RT_PM_SLEEP_FOREVER` / `rt_pm_us_to_cycles(us)` | 无限期深睡常量 / 零除法微秒转 32K 周期 |
| `rt_mode.h` | `rt_mode_init()` / `rt_mode_register()` / `rt_mode_start()` | 初始化、注册三模描述符并启动初始模式 |
| `rt_mode.h` | `rt_mode_request()` / `rt_mode_is_switching()` / `rt_mode_process_switch()` | 异步请求、查询与推进模式切换（返回 1 时裸机循环必须 `break`） |
| `esb_radio.h` | `esb_radio_start()` / `esb_radio_stop()` / `esb_radio_send_test()` / `esb_radio_poll()` | ESB 启停（含 FACT、LLE 所有权、`LL_DBG_FLAGS`）与收发轮询 |
| `board.h` | `board_init()` / `setup_peripherals()` / `board_uart_is_idle()` | 板级初始化与串口发送空闲检测 |

---

## 六、开发注意事项

1. **严禁读写 SysTick 寄存器**
   NoOS 下（Companion `v20.4.49+`），SysTick 由 Platform 内部的 `platform_sleep_timer` 独占。应用若自行开启或修改 `SysTick->CTRL/LOAD/VAL`，会破坏 WFI 与 32K 校准期间的定时唤醒兜底。定时统一使用 `platform_get_us_time()`、`platform_set_timer()` 或片上通用 Timer。
2. **无唤醒中断外设忙时，应在主循环中跳过低功耗入口，而非依赖 `sleep_allowed` 返回 0**
   例如 UART0 TX FIFO 仍有字节未发完时进入 `rt_pm_24g_idle()`，若此时靠 `sleep_allowed` 返回 0 阻止深睡，ROM 会带着定时周期退化进 6.1 MHz WFI；由于 UART TX 发完不产生中断，CPU 会停留在 WFI 直到定时唤醒，拉高平均功耗。所有无唤醒中断的轮询外设，应在调用低功耗入口前于应用 `while(1)` 中判忙并直接 `continue`。
3. **切勿将 `PLATFORM_CFG_RT_CLK_CALI_PERIOD` 设为 `0`**
   ROM 判定条件为 `now > nextCaliTime`，更新方式为 `nextCaliTime = now + caliPeriod`。传 `0` 不会关闭校准，而是变成每秒反复触发校准，持续拉高功耗并打断 2.4G 发包。想减少自动校准频率应填大值（最大 `65535` 秒）。
4. **切出 2.4G 必须显式恢复 `PLATFORM_CFG_LL_DBG_FLAGS`**
   2.4G 模式下通过 `platform_config(PLATFORM_CFG_LL_DBG_FLAGS, 32)` 开启 `DBG_FLAG_ISOLATED`。ROM 的 `btstack_reset()` / `lldInit()` 不会清零 `lldEnv.dbgFlags`，且该接口是覆盖写入。退出 2.4G 时若未恢复为 BLE 所需标志（默认 `0x10`），BLE 将收不到 `LLEFUN` 的收包与事件中断。
5. **不要在深睡唤醒后跳过 FACT 检查直接写 LLE 寄存器**
   ING20 从 Deep Sleep 醒来默认处于 `CPU_ACTIVE (CACT)`，共享内存桥在 SYS 侧。直接调用 `ingesb_lle_init()` 或写 LLE 寄存器会异常，必须经由 `platform_lle_acquire_fact()` 切至 `FULL_ACTIVE (FACT)` 并确认无校准后再初始化。
6. **软重启必须调用 `platform_reset()`，勿用裸 `NVIC_SystemReset()`**
   `2_platform_companion` 默认以 `launch_platform(7)` 开启了 Flash 4-SPI 连续读模式。直接调 `NVIC_SystemReset()` 或通过 SWD 发 `SYSRESETREQ` 不会退出 Flash 连续读模式，重启后 ROM 取指会触发 `IACCVIOL` HardFault。软件重启统一走 `platform_reset()`（内部先退出连续读模式），硬件复位请拉低 `nRESET` 或重新上电。
7. **不建议在主循环中使用长阻塞延时 `delay_ms()`**
   长阻塞延时既会拖慢模式切换与射频轮询，也会阻碍系统进入 WFI/Deep Sleep。建议基于 `platform_get_us_time()` 做非阻塞差值判断。
8. **深睡状态下的调试与唤醒**
   芯片处于 Deep Sleep 时 SWD 无响应且 UART0 已掉电。重新烧录需先进入 Boot 模式；若调试期间希望通过串口唤醒深睡，需在 `app_sys_sleep_prepare()` 中将 UART0 RX 配置为 GPIO 唤醒源。

---

## 七、调试命令

UART0 默认 `115200 8N1`，命令以 `\r\n` 结束：

| 命令 | 说明 |
| :--- | :--- |
| `h` / `?` | 打印帮助菜单 |
| `24g` / `usb` / `ble` | 切换至 2.4G / USB / BLE 模式 |
| `lp` / `lp0` | 开启或关闭 2.4G 500 ms 周期 ESB 发包 + 原位 Deep Sleep |
| `cali [sec]` | 调整 32K 周期校准间隔（默认 10 s，最小 2 s，用于压力测试） |
| `stat` | 打印低功耗计数（`tick` / `defer` / `delta` / `before` / `normal` / `abort` / `unprep` / `skip` / `mode`） |
| `short` | 验证 `< 100` cycles（~2 ms）短窗口统一 WFI 路径无卡死 |
