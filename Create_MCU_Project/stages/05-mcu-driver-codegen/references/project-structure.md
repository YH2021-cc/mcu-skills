# 项目结构规范（按 构建 × 运行 × GUI 组合）

> 真实参考工程：`references/example-baremetal-layered.md`（App / Middleware / Driver / Port，STM32F103 + Keil + 裸机 + Shell）。

## 一、分层原则

```
app_main（主流程编排）
      │  只调 App 服务/业务
      ▼
App 服务/业务（app_tem_hum / app_control / app_status / app_time …）
      │  业务逻辑 + 调用 Driver（板外芯片）/ Port（板载小件）
      ▼
Driver（板外芯片驱动：TM1637 / SHT30 / W25Q64 …，句柄模式）
      │  只调 Port 总线/GPIO/延时，不碰 HAL/引脚
      ▼
Port（BSP 板级：引脚/时钟/MSP/总线/片内 Flash/板载小件）
      │  唯一 include HAL 的用户层
      ▼
Drivers（CMSIS + HAL / StdPeriph）

Middleware（自写通用组件：notify/soft_timer/shell）
Common（自写无硬件工具：ring buffer/CRC）
ThirdParty（外部库：MultiButton/FreeRTOS/LVGL）
UI（LVGL 界面）：调 App 接口，不碰硬件
```

### 参考成熟项目（为什么这样分层）

| 来源 | 对应做法 |
| --- | --- |
| [ST UM2388 4.4 Project organization](https://www.st.com/resource/en/user_manual/dm00488260-development-guidelines-for-stm32cube-firmware-packs-stmicroelectronics.pdf) | Advanced 结构按模块/中间件组织工程；Application / Middleware / Drivers 分层 |
| [ST STM32Cube architecture overview](https://dev.st.com/stm32cube-docs/embedded-software/2.1.0/en/architecture/architecture-overview.html) | Application → Middleware → Port/HAL → Drivers 的模块化架构 |
| [ARM MDK-Middleware](https://github.com/ARM-software/MDK-Middleware) | Middleware 提供硬件无关 API，靠 board/Port 层适配硬件 |
| [Layered HAL/Port 说明](https://github.com/Dr-Sergey/learn_cpp/blob/d50433b28de4e300f3cbbc2aec2042f32938d984/31_Project_Architecture/Design_embedded_software_architecture_with_layered_HAL_and_Port.md) | Port 只做板级初始化与引脚/时钟，应用不直接碰寄存器 |

**结论**：

- **Driver = 板外芯片驱动层**：TM1637/SHT30/W25Q64/ESP8266；只调 Port 总线/GPIO/延时，状态在调用方句柄
- **Port = BSP 板级层**：引脚、时钟、MSP、NVIC、DMA、总线、片内 Flash、板载 LED/按键/蜂鸣器；不含芯片协议
- **Middleware = 自写通用组件层**：notify/soft_timer/shell，不写业务、不依赖 HAL
- **Common = 自写无硬件工具层**：ring buffer/CRC，任何层可用
- **ThirdParty = 外部库层**：MultiButton/FreeRTOS/LVGL，不改上游、锁版本、适配层收敛 include

## 二、通用目录树

> 下面是**最大集合**；构建系统二选一：
> - **CMake**：只生成 `CMakeLists.txt` + `cmake/`，**没有 `MDK-ARM/`**
> - **Keil**：只生成 `MDK-ARM/<project>.uvprojx`，**没有 `CMakeLists.txt`/`cmake/`**

```
<project>/
├── CMakeLists.txt                # CMake 版；Keil 版没有
├── cmake/
│   └── arm-none-eabi.cmake       # CMake 版；Keil 版没有
├── MDK-ARM/                      # Keil 版；CMake 版没有
│   └── <project>.uvprojx
├── App/                          # 业务（app_main 编排 + 服务）
│   ├── app_main.c                # 裸机入口 / RTOS 启动
│   ├── app_tasks.c/h             # RTOS 任务（如用）
│   ├── app_common.h              # app_status_t
│   ├── app_system.c/h            # 系统初始化：app_system_init → port_board_init
│   ├── app_event.c/h             # 事件总线（如用：订阅/发布/分发）
│   ├── app_control.c/h           # 业务策略（只收业务数值）
│   ├── app_tem_hum.c/h           # 温湿度服务：持有 drv_dht11 句柄
│   ├── app_light.c/h             # 光照服务：持有 drv_bh1750 句柄
│   ├── app_status.c/h            # 状态指示服务：封装 port_led
│   ├── app_time.c/h              # 时基服务：封装 port_tick
│   └── app_config.h              # 业务参数（阈值/周期/默认模式）
├── Middleware/                   # 自写通用组件（notify/soft_timer/shell）
├── Driver/                        # 板外芯片驱动（不碰 HAL/引脚）
│   ├── tm1637/drv_tm1637.c/h
│   ├── sht30/drv_sht30.c/h
│   ├── w25q64/drv_w25q64.c/h
│   ├── esp8266/drv_esp8266.c/h
│   └── fan/drv_fan.c/h
├── Port/                          # BSP 板级（与板子强相关）
│   ├── port_pin_map.h             # 引脚别名（<名>_GPIO_PORT / <名>_GPIO_PIN）
│   ├── port_config.h              # 总线/地址/时序/超时/时钟
│   ├── port_board.c/h             # 板级初始化：统一调 MX_*（CubeMX 方法1）
│   ├── port_msp.c/h               # HAL_*_MspInit、时钟、NVIC、DMA
│   ├── port_common.h              # port_status_t 错误码
│   ├── port_gpio.c/h              # GPIO 抽象（port/pin 参数，不用结构体）
│   ├── port_delay.c/h             # 硬件延时（DWT/TIM/SysTick，禁止软件延时）
│   ├── port_usart.c/h             # 调试串口
│   ├── port_i2c.c/h               # 软件/硬件 I2C 总线（含锁）
│   ├── port_spi.c/h
│   ├── port_flash.c/h             # 片内 Flash
│   ├── port_key.c/h               # 板载按键
│   ├── port_led.c/h               # 板载 LED
│   └── port_buzzer.c/h            # 板载蜂鸣器
├── Common/                        # 自写无硬件工具（ring buffer/CRC）
├── ThirdParty/                    # 外部库（MultiButton/FreeRTOS/LVGL），不改上游
├── Core/                          # 启动、系统、中断
│   ├── main.c                    # 只做初始化 + 进入 app_main
│   ├── stm32f1xx_it.c/h          # 中断入口
│   ├── stm32f1xx_hal_msp.c       # HAL MSP（HAL 工程）
│   └── system_stm32f1xx.c
├── Drivers/                       # CMSIS + HAL/StdPeriph（不动）
│   ├── CMSIS/
│   └── STM32F1xx_HAL_Driver/
├── UI/                           # GUI（如用）
│   ├── ui_init.c/h
│   ├── ui_home.c/h
│   └── ui_assets/
├── Config/
│   ├── STM32F103C8Tx_FLASH.ld    # CMake 链接脚本
│   └── startup_stm32f103xb.s
├── tests/
│   └── host/                     # 纯逻辑 host 测试（不加入目标工程）
│       ├── hal_stub/
│       ├── fake/
│       └── test_*.c
└── Docs/
    ├── convention-sheet.md       # 工程约定书
    ├── module-boundaries.md      # 模块边界/启动顺序/可裁剪
    ├── memory-budget.md          # 内存预估
    └── change-log.md
```

### Port/BSP 与 Driver 的边界

| 对象 | 目录 |
| --- | --- |
| 引脚、时钟、MSP、NVIC、DMA、总线、片内 Flash、板载 LED/按键/蜂鸣器 | `Port/` |
| TM1637/SHT30/W25Q64/ESP8266 等板外芯片 | `Driver/<dev>/drv_<dev>.c/h` |
| 自写通用组件 | `Middleware/` |
| 自写无硬件工具 | `Common/` |
| 外部库 | `ThirdParty/` |

**硬规则**：

- Driver 可以 include Port 的总线/GPIO/延时头，但不 include HAL/`port_pin_map.h`
- Driver 不出现 `GPIO_TypeDef`/引脚宏/`HAL_*`/`huart`
- Driver 状态在调用方句柄；`.c` 只允许 `static const` 常量/ops
- App 持有 Driver 句柄；换板只改 Port，换芯片只改 Driver
- 板载 LED/按键/蜂鸣器可直接放 Port，不强行套 Driver
- 单一实现直接调用；多类型/多实现才用 ops + ctx

## 三、四种组合

### 组合 1：CMake + 裸机（无 GUI）

```
project/
├── CMakeLists.txt
├── cmake/arm-none-eabi.cmake
├── Core/ main.c, stm32f1xx_it.c, system_stm32f1xx.c
├── Drivers/ CMSIS, HAL
├── Port/ port_pin_map.h, port_config.h, port_board, port_msp, port_delay, port_gpio, port_usart, port_i2c, port_flash
├── Driver/ tm1637, sht30, w25q64 …（drv_*.c/h）
├── Common/ ringbuf, crc
├── ThirdParty/ 外部库
├── App/ app_main.c, app_*.c, app_config.h
├── Config/ startup.s, *.ld
└── Docs/
```

### 组合 2：CMake + FreeRTOS（无 GUI）

```
project/
├── CMakeLists.txt
├── cmake/arm-none-eabi.cmake
├── Core/ main.c（只调 app_main）, it.c
├── Drivers/
├── Port/ port_pin_map.h, port_config.h, port_board, port_msp, port_delay, port_gpio, port_usart, port_i2c, port_flash
├── Driver/ tm1637, sht30, w25q64 …（drv_*.c/h）
├── Common/ ringbuf, crc
├── ThirdParty/ FreeRTOS/（含 FreeRTOSConfig.h）
├── App/ app_main.c（创建任务）, app_tasks.c, app_*.c, app_config.h
├── Config/
└── Docs/
```

### 组合 3：Keil + 裸机（无 GUI）

```
project/
├── MDK-ARM/ <project>.uvprojx
├── Core/ main.c, it.c, system_stm32f1xx.c
├── Drivers/
├── Port/ port_*.c/h（BSP 板级）
├── Driver/ tm1637, sht30, w25q64 …（drv_*.c/h）
├── Common/ ringbuf, crc
├── ThirdParty/ 外部库
├── App/ app_main.c, app_*.c, app_config.h
├── Config/ startup_stm32f103xb.s
└── Docs/
```

**Keil 分组**（与目录一致）：

```
Project
├── Application   : Core/main.c, Core/启动
├── App           : App/*.c
├── Driver        : Driver/<dev>/*.c（板外芯片）
├── Port          : Port/*.c（BSP 板级）
├── Common        : Common/*.c
├── ThirdParty    : ThirdParty/（外部库）
├── Middleware    : Middleware/*.c（自写通用组件）
├── Drivers       : CMSIS, HAL/StdPeriph
└── Doc           : README（可选）
```

### 组合 4：CMake/Keil + FreeRTOS + LVGL

```
project/
├── ...
├── Driver/ tm1637, sht30, w25q64 …（drv_*.c/h）
├── App/ app_main.c, app_tasks.c, app_*.c, app_config.h
├── Port/ port_*.c/h（BSP 板级）
├── Common/ ringbuf, crc
├── ThirdParty/
│   ├── FreeRTOS/
│   └── lvgl/（含 lv_conf.h、lvgl.h）
├── UI/ ui_init.c/h, ui_home.c/h, ui_assets/
└── Config/
```

LVGL 的 `lv_conf.h` 放在 `ThirdParty/lvgl/` 或 `Config/`，**只维护一份**。

## 四、配置归属

| 配置 | 放哪 | 例子 |
| --- | --- | --- |
| 引脚别名 / 描述 | `Port/port_pin_map.h` | `DHT11_DATA_GPIO_PORT`、`DHT11_DATA_GPIO_PIN` |
| 总线/地址/时序/超时 | `Port/port_config.h` | `I2C_TIMEOUT_MS`、`DHT11_TIMEOUT_MS` |
| 业务参数 | `App/app_config.h` | `TEMP_TARGET_C`、`SAMPLE_PERIOD_MS` |
| 器件实例配置 | App 持有的 `struct drv_<dev>` 句柄；板载小件放 Port | 两路 SHT30 的不同地址 |
| 驱动/边界 | 约定书/`Docs/module-boundaries.md` | Port=BSP；Driver=板外芯片；无 static 实例 |
| 事件总线 | 约定书 + `App/app_event.c/h`（如用） | 事件号、队列深度、满策略 |
| Host 测试 | `tests/host/` | 纯逻辑测试、HAL 桩 |
| 启动顺序 | `Docs/module-boundaries.md` | 板级 → 时基 → 服务 → 业务 |
| RTOS 配置 | `ThirdParty/FreeRTOS/FreeRTOSConfig.h` | 堆、tick、优先级 |
| GUI 配置 | `ThirdParty/lvgl/lv_conf.h` | 色深、显存、字体 |
| 内存预算 | `Docs/memory-budget.md` | Flash/RAM/栈/堆/缓冲 |

**禁止**：引脚别名散落到 Driver/App；把端口/引脚打包成任何结构体（旧 `bsp_gpio_t` 也不行）；Driver 直接写死 HAL/引脚；Port 写芯片协议/业务；Middleware/Common 写业务或依赖 HAL；`drv_<dev>.h` 出现 HAL/引脚。

## 五、文件职责

| 目录 | 放什么 | 不放什么 |
| --- | --- | --- |
| Core | 启动、时钟、中断入口 | 业务逻辑、器件驱动 |
| Port | BSP 板级：引脚映射、时钟、MSP、NVIC、DMA、总线、片内 Flash、板载 LED/按键/蜂鸣器 | 业务规则、芯片协议 |
| Driver | 板外芯片驱动：TM1637/SHT30/W25Q64/ESP8266；句柄模式；只调 Port | 业务规则、界面、引脚宏、HAL、`static` 实例状态 |
| Middleware | 自写通用组件：notify/soft_timer/shell | 外部库源码、业务、HAL |
| Common | 自写无硬件工具：ring buffer/CRC | HAL、业务、外部库 |
| ThirdParty | 外部库：MultiButton/FreeRTOS/LVGL | 被随意修改；直接扩散 include |
| App | app_main + 服务/业务 + 事件总线（如用） | 引脚、寄存器、裸时序 |
| UI | 界面创建与更新 | 业务计算、硬件访问 |
| Config | 启动文件、链接脚本 | 业务代码 |
| tests/host | 纯逻辑测试、HAL 桩、fake | 目标固件代码 |

**Driver 内部约定（板外芯片）**：

- 一类芯片一个目录：`Driver/<dev>/drv_<dev>.c/h`
- 句柄模式：`struct drv_<dev>` 实例由 App/Port 持有；`.c` 不写 `static struct` 实例状态
- 多实例：`static struct drv_sht30 s_a, s_b;` 或 App 内数组；不复制代码
- `Driver` 可 include `port_i2c.h`/`port_spi.h`/`port_gpio.h`/`port_delay.h`，不 include HAL/`port_pin_map.h`
- `Driver` 不出现 `GPIO_TypeDef`/引脚宏/`HAL_*`/`huart`
- 单一实现直接调用；多类型/多实现才用 `ops + void *ctx`（见 P1 后续参考）
- 板载 LED/按键/蜂鸣器直接放 Port，不强行套 Driver
- 不依赖 App/UI/Middleware；不写业务逻辑

## 六、依赖方向检查

```
app_main → App 服务/业务 → Driver（板外芯片） → Port（BSP） → Drivers
App → Port（板载小件/初始化/时基）
UI → App
App/Port → Middleware / Common
ThirdParty：由适配层接入；库本身零硬件依赖
Middleware / Common 不依赖 App/Driver/Port
```

- `app_main` 只能 include `app_*.h`；不能 include Driver/Port 头文件
- App 业务可 include Driver 公开头；板载小件/初始化可 include Port 公开头
- Driver 只 include Port 总线/GPIO/延时头；不 include HAL/引脚
- Driver 不互相 include；需要组合时在 App 层做
- Middleware / Common 不 include App/Driver/Port 业务头
- ThirdParty 只在适配层 include
- RTOS 下总线互斥由 App 注入：Port 提供 `port_i2c_lock/unlock` 弱函数（默认空实现）

## 七、新增模块检查表

- [ ] 判断对象是板载还是板外：板载 → Port；板外芯片 → Driver
- [ ] Driver：`Driver/<dev>/drv_<dev>.c/h`，实例状态在 App/Port 句柄
- [ ] Driver `.c` 无 `static struct` 实例（只允许 `static const` 常量/ops）
- [ ] 引脚宏在 `Port/port_pin_map.h`；Driver 不出现 `GPIO_TypeDef`/引脚/HAL
- [ ] Driver 只调 Port 总线/GPIO/延时；Port 不写芯片协议
- [ ] 单一实现没有强套 ops；多类型/多实现才用 ops + ctx
- [ ] 模块边界四条自检通过；启动顺序表已更新
- [ ] 可裁剪：移除该模块 `.c` 后能链接或只需桩
- [ ] 文件头、函数、变量注释齐全
- [ ] 内存预估已更新（`Docs/memory-budget.md`）
- [ ] 已加入 CMake 源文件列表 / Keil 的分组
- [ ] App 服务封装该器件，`app_main` 只调 App 接口
- [ ] 纯逻辑如可测，已加 `tests/host/test_*.c`
- [ ] 不反向依赖 App/UI
