# 项目结构规范（按 构建 × 运行 × GUI 组合）

## 一、分层原则

```
app_main（主流程编排）
      │  只调 App 服务/业务
      ▼
App 服务/业务（app_tem_hum / app_control / app_status / app_time …）
      │  业务逻辑 + 封装器件
      ▼
Components（器件驱动：DHT11 / BH1750 / OLED / ESP8266 …）
      │  协议与器件操作，通过 BSP 访问硬件
      ▼
BSP（板级支持：引脚映射 / 总线 / 硬件延时 / 板载小件）
      │  只调用库函数
      ▼
Drivers（CMSIS + HAL / StdPeriph）

Middleware（FreeRTOS / LVGL / FATFS）：独立第三方库，不依赖 App/Components/BSP 业务
UI（LVGL 界面）：调 App 接口，不碰硬件
```

### 参考成熟项目（为什么这样分层）

| 来源 | 对应做法 |
| --- | --- |
| [ST UM2388 4.4 Project organization](https://www.st.com/resource/en/user_manual/dm00488260-development-guidelines-for-stm32cube-firmware-packs-stmicroelectronics.pdf) | Advanced 结构按模块/中间件组织工程；Application / Middleware / Drivers 分层 |
| [ST STM32Cube architecture overview](https://dev.st.com/stm32cube-docs/embedded-software/2.1.0/en/architecture/architecture-overview.html) | Application → Middleware → BSP/HAL → Drivers 的模块化架构 |
| [ARM MDK-Middleware](https://github.com/ARM-software/MDK-Middleware) | Middleware 提供硬件无关 API，靠 board/BSP 层适配硬件 |
| [Layered HAL/BSP 说明](https://github.com/Dr-Sergey/learn_cpp/blob/d50433b28de4e300f3cbbc2aec2042f32938d984/31_Project_Architecture/Design_embedded_software_architecture_with_layered_HAL_and_BSP.md) | BSP 只做板级初始化与引脚/时钟，应用不直接碰寄存器 |

**结论**：

- **Components = 器件驱动层**：一类器件一个目录，协议/操作放这里，可复用、可多实例
- **BSP = 板级支持层**：引脚、总线、时钟、硬件延时、板载小件；不含器件协议
- **Middleware = 第三方库层**：FreeRTOS/LVGL/FatFS 等，只做移植与配置，不写业务

## 二、通用目录树

```
<project>/
├── CMakeLists.txt                # CMake 根（Keil 工程不需要）
├── cmake/
│   └── arm-none-eabi.cmake       # CMake 工具链
├── MDK-ARM/                      # Keil 工程目录（Keil 时）
│   └── <project>.uvprojx
├── Core/                         # 启动与系统
│   ├── main.c                    # 只做初始化 + 进入 app_main
│   ├── stm32f1xx_it.c/h          # 中断入口
│   ├── stm32f1xx_hal_msp.c       # HAL MSP（HAL 工程）
│   └── system_stm32f1xx.c
├── Drivers/
│   ├── CMSIS/
│   └── STM32F1xx_HAL_Driver/     # 或 StdPeriph 的 Libraries/
├── BSP/                          # 板级支持（与板子强相关）
│   ├── bsp_pin_map.h             # 引脚别名（<名>_GPIO_PORT / <名>_GPIO_PIN）
│   ├── bsp_config.h              # 总线/地址/时序/超时/时钟
│   ├── bsp_board.c/h             # 板级初始化：统一调 MX_*（CubeMX 方法1）
│   ├── bsp_common.h              # bsp_status_t 错误码
│   ├── bsp_gpio.c/h              # GPIO 抽象（port/pin 参数，不用结构体）
│   ├── bsp_delay.c/h             # 硬件延时（DWT/TIM/SysTick，禁止软件延时）
│   ├── bsp_usart.c/h             # 调试串口
│   ├── bsp_i2c.c/h               # 软件/硬件 I2C 总线（含锁）
│   ├── bsp_spi.c/h
│   ├── bsp_led.c/h               # 板载 LED
│   ├── bsp_key.c/h               # 板载按键
│   └── port_<dev>.c/h            # 分离模式：Port 实现 + 静态工厂（可选）
├── Components/                   # 器件驱动（可复用、可多实例）
│   ├── dht11/
│   │   └── dht11.c/h             # 合并模式：Driver+Port 合一
│   ├── bh1750/
│   │   └── bh1750.c/h            # 光照
│   ├── oled/
│   │   ├── oled.c/h
│   │   └── oled_font.h
│   ├── led/
│   │   └── drv_led.h             # 分离模式：Driver 接口，不碰 HAL/引脚（可选）
│   ├── esp8266/
│   │   └── esp8266.c/h
│   └── fan/
│       └── fan.c/h
├── Middleware/                   # 第三方库
│   ├── FreeRTOS/
│   └── lvgl/
├── App/                          # 业务（app_main 只编排）
│   ├── app_main.c                # 裸机入口 / RTOS 启动
│   ├── app_tasks.c/h             # RTOS 任务（如用）
│   ├── app_common.h              # app_status_t
│   ├── app_system.c/h            # 系统初始化：app_system_init → bsp_board_init
│   ├── app_event.c/h             # 事件总线（如用：订阅/发布/分发）
│   ├── app_control.c/h           # 业务策略（只收业务数值）
│   ├── app_tem_hum.c/h           # 温湿度服务：封装 Components/dht11
│   ├── app_light.c/h             # 光照服务：封装 Components/bh1750
│   ├── app_status.c/h            # 状态指示服务：封装 bsp_led
│   ├── app_time.c/h              # 时基服务：封装 bsp_delay
│   └── app_config.h              # 业务参数（阈值/周期/默认模式）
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

### 器件驱动两种模式

| 模式 | 文件 | 适用 |
| --- | --- | --- |
| 合并模式 | `Components/<dev>/<dev>.c/h`，cfg 带 port/pin | 单板、单一实现、小项目 |
| 分离模式 | `Components/<dev>/drv_<dev>.h` + `BSP/port_<dev>.c/h` | 多板、多实现、需桩测试/复用 |

分离模式硬规则：

- `drv_<dev>.h` 不出现 `GPIO_TypeDef`、引脚宏、`HAL_*`
- Port 文件才 include BSP/HAL，负责引脚/极性/句柄
- App 只 include `drv_<dev>.h`；换板只换 Port
- 工厂用静态实例，不 malloc
- 合并模式不是错，但要能一句话说明取舍

## 三、四种组合

### 组合 1：CMake + 裸机（无 GUI）

```
project/
├── CMakeLists.txt
├── cmake/arm-none-eabi.cmake
├── Core/ main.c, stm32f1xx_it.c, system_stm32f1xx.c
├── Drivers/ CMSIS, HAL
├── BSP/ bsp_pin_map.h, bsp_config.h, bsp_board, bsp_delay, bsp_usart, bsp_i2c
├── Components/ dht11, bh1750, oled …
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
├── BSP/ bsp_pin_map.h, bsp_config.h, bsp_board, bsp_delay, bsp_usart, bsp_i2c
├── Components/ dht11, bh1750, oled …
├── App/ app_main.c（创建任务）, app_tasks.c, app_*.c, app_config.h
├── Middleware/ FreeRTOS/（含 FreeRTOSConfig.h）
├── Config/
└── Docs/
```

### 组合 3：Keil + 裸机（无 GUI）

```
project/
├── MDK-ARM/ <project>.uvprojx
├── Core/ main.c, it.c, system_stm32f1xx.c
├── Drivers/
├── BSP/ bsp_*.c/h（板级）
├── Components/ <器件>/*.c/h
├── App/ app_main.c, app_*.c, app_config.h
├── Config/ startup_stm32f103xb.s
└── Docs/
```

**Keil 分组**（与目录一致）：

```
Project
├── Application   : Core/main.c, App/*.c
├── Components    : Components/*/*.c
├── BSP           : BSP/*.c
├── Drivers       : CMSIS, HAL/StdPeriph
├── Middleware    : FreeRTOS（如用）、lvgl（如用）
└── Doc           : README（可选）
```

### 组合 4：CMake/Keil + FreeRTOS + LVGL

```
project/
├── ...
├── Components/ dht11, bh1750, oled …
├── App/ app_main.c, app_tasks.c, app_*.c, app_config.h
├── BSP/ bsp_*.c/h
├── UI/ ui_init.c/h, ui_home.c/h, ui_assets/
├── Middleware/
│   ├── FreeRTOS/
│   └── lvgl/（含 lv_conf.h、lvgl.h）
└── Config/
```

LVGL 的 `lv_conf.h` 放在 `Middleware/lvgl/` 或 `Config/`，**只维护一份**。

## 四、配置归属

| 配置 | 放哪 | 例子 |
| --- | --- | --- |
| 引脚别名 / 描述 | `BSP/bsp_pin_map.h` | `DHT11_DATA_GPIO_PORT`、`DHT11_DATA_GPIO_PIN` |
| 总线/地址/时序/超时 | `BSP/bsp_config.h` | `I2C_TIMEOUT_MS`、`DHT11_TIMEOUT_MS` |
| 业务参数 | `App/app_config.h` | `TEMP_TARGET_C`、`SAMPLE_PERIOD_MS` |
| 器件实例配置 | App 服务里的 `static const struct xxx_cfg`（引脚来自 BSP） | 两路 DHT11 的不同引脚 |
| 驱动模式 | 约定书/`Docs/module-boundaries.md` | 合并 / Driver+Port 分离 |
| 事件总线 | 约定书 + `App/app_event.c/h`（如用） | 事件号、队列深度、满策略 |
| Host 测试 | `tests/host/` | 纯逻辑测试、HAL 桩 |
| 启动顺序 | `Docs/module-boundaries.md` | 板级 → 时基 → 服务 → 业务 |
| RTOS 配置 | `Middleware/FreeRTOS/FreeRTOSConfig.h` | 堆、tick、优先级 |
| GUI 配置 | `Middleware/lvgl/lv_conf.h` | 色深、显存、字体 |
| 内存预算 | `Docs/memory-budget.md` | Flash/RAM/栈/堆/缓冲 |

**禁止**：引脚别名散落到 App/Components（应由 BSP 定义，用 `_GPIO_PORT` / `_GPIO_PIN` 传参）；用 `bsp_gpio_t` 结构体打包引脚；Components 直接写死端口；BSP 写器件协议；Middleware 写业务；`drv_<dev>.h` 出现 HAL/引脚。

## 五、文件职责

| 目录 | 放什么 | 不放什么 |
| --- | --- | --- |
| Core | 启动、时钟、中断入口 | 业务逻辑、器件驱动 |
| BSP | 引脚映射、总线、硬件延时、板级初始化、板载 LED/按键、**Port 实现** | 器件协议、业务规则、Driver 抽象头 |
| Components | 器件驱动（协议/寄存器/时序）、可多实例、**Driver 接口（分离模式）** | 业务规则、界面、引脚宏、HAL |
| Middleware | FreeRTOS/LVGL/FatFS 等第三方库 | 业务代码 |
| App | app_main + 服务/业务 + 事件总线（如用） | 引脚、寄存器、裸时序 |
| UI | 界面创建与更新 | 业务计算、硬件访问 |
| Config | 启动文件、链接脚本 | 业务代码 |
| tests/host | 纯逻辑测试、HAL 桩、fake | 目标固件代码 |

**Components 内部约定**：

- 一类器件一个目录：`Components/<器件>/<器件>.c/h`（合并模式）或 `drv_<器件>.h`（分离模式）
- 驱动用 C 面向对象：`struct <器件>_dev`（实例）+ `struct <器件>_ops`（虚表）+ `struct <器件>_cfg`（配置）+ `struct <器件>_state`（状态）
- 支持多实例：同一器件可创建多个 `struct <器件>_dev`，配置不同（引脚/地址/超时）
- 合并模式通过 BSP 接口访问硬件（`bsp_i2c_*`、`bsp_gpio_*(port, pin)`、`bsp_delay_us`），不直接写寄存器
- 分离模式：`drv_<器件>.h` 不 include BSP/HAL、不含 `GPIO_TypeDef`/引脚；`BSP/port_<器件>.c` 才碰硬件并实现 ops + 静态工厂
- 不依赖 App/UI/Middleware；不写业务逻辑

## 六、依赖方向检查

```
app_main → App 服务/业务 → Components（Driver 接口/合并驱动） → BSP（Port/总线） → Drivers
UI → App
App/Components → Middleware API（如 FreeRTOS/LVGL）
Middleware 不依赖 App/Components/BSP 业务
```

- `app_main` 只能 include `app_*.h`；不能 include Components/BSP 头文件
- App 业务可 include Components 公开头；Components 可 include BSP 公开头
- 分离模式：App 只 include `drv_<dev>.h`；`drv_<dev>.h` 不 include BSP/HAL；`BSP/port_<dev>.c` 实现 ops
- Components 不互相 include；需要组合时在 App 层做
- Middleware 不 include App/Components/BSP 的业务头文件
- RTOS 下总线互斥由 App 注入：BSP 提供 `bsp_i2c_lock/unlock` 弱函数（默认空实现）

## 七、新增模块检查表

- [ ] 已选驱动模式：合并 / Driver+Port 分离，并写进约定书
- [ ] 合并模式：`Components/<器件>/<器件>.c/h`（不是 BSP）
- [ ] 分离模式：`Components/<器件>/drv_<器件>.h`（无 HAL/引脚）+ `BSP/port_<器件>.c/h`
- [ ] 引脚宏在 `BSP/bsp_pin_map.h`；`drv_<器件>.h` 不出现 `GPIO_TypeDef`/引脚
- [ ] 器件驱动使用 BSP 接口，不直接写寄存器
- [ ] 驱动采用 C 面向对象：dev/ops/cfg/state，可多实例
- [ ] 模块边界四条自检通过；启动顺序表已更新
- [ ] 可裁剪：移除该模块 `.c` 后能链接或只需桩
- [ ] 文件头、函数、变量注释齐全
- [ ] 内存预估已更新（`Docs/memory-budget.md`）
- [ ] 已加入 CMake 源文件列表 / Keil 的分组
- [ ] App 服务封装该器件，`app_main` 只调 App 接口
- [ ] 纯逻辑如可测，已加 `tests/host/test_*.c`
- [ ] 不反向依赖 App/UI
