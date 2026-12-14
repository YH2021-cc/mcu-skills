# 项目结构规范（按 构建 × 运行 × GUI 组合）

> 真实参考工程：`references/example-baremetal-layered.md`（App / Middleware / Driver / Port，STM32F103 + Keil + 裸机 + Shell）。

## 一、分层原则

```
app_main（主流程编排）
      │  只调 App 服务/业务
      ▼
App 服务/业务（app_tem_hum / app_control / app_status / app_time …）
      │  业务逻辑 + 封装器件
      ▼
Driver（器件接口：DHT11 / BH1750 / OLED …，只描述能力/ops）
      │  不碰 HAL/引脚
      ▼
Port（板级实现：引脚映射 / 总线 / 硬件延时 / 器件 ops + 工厂）
      │  只调用库函数
      ▼
Drivers（CMSIS + HAL / StdPeriph）

Middleware（FreeRTOS / LVGL / FATFS）：独立第三方库，不依赖 App/Driver/Port 业务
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

- **Driver = 器件驱动层**：一类器件一个目录，协议/操作放这里，可复用、可多实例
- **Port = 板级支持层**：引脚、总线、时钟、硬件延时、板载小件；不含器件协议
- **Middleware = 第三方库层**：FreeRTOS/LVGL/FatFS 等，只做移植与配置，不写业务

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
│   ├── app_tem_hum.c/h           # 温湿度服务：封装 drv_dht11
│   ├── app_light.c/h             # 光照服务：封装 drv_bh1750
│   ├── app_status.c/h            # 状态指示服务：封装 drv_led
│   ├── app_time.c/h              # 时基服务：封装 port_delay
│   └── app_config.h              # 业务参数（阈值/周期/默认模式）
├── Middleware/                   # 第三方库
│   ├── FreeRTOS/
│   └── lvgl/
├── Driver/                        # 器件接口层（只描述能力）
│   ├── led/
│   │   └── drv_led.h
│   ├── dht11/
│   │   └── drv_dht11.h
│   ├── bh1750/
│   │   └── drv_bh1750.h
│   ├── oled/
│   │   ├── drv_oled.h
│   │   └── oled_font.h
│   ├── esp8266/
│   │   └── drv_esp8266.h
│   └── fan/
│       └── drv_fan.h
├── Port/                          # 板级/移植层（与板子强相关）
│   ├── port_pin_map.h             # 引脚别名（<名>_GPIO_PORT / <名>_GPIO_PIN）
│   ├── port_config.h              # 总线/地址/时序/超时/时钟
│   ├── port_board.c/h             # 板级初始化：统一调 MX_*（CubeMX 方法1）
│   ├── port_common.h              # port_status_t 错误码
│   ├── port_gpio.c/h              # GPIO 抽象（port/pin 参数，不用结构体）
│   ├── port_delay.c/h             # 硬件延时（DWT/TIM/SysTick，禁止软件延时）
│   ├── port_usart.c/h             # 调试串口
│   ├── port_i2c.c/h               # 软件/硬件 I2C 总线（含锁）
│   ├── port_spi.c/h
│   ├── port_key.c/h               # 板载按键
│   └── port_<dev>.c/h             # 每个器件的 Port 实现 + 静态工厂（默认）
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

### 器件驱动两种模式

| 模式 | 文件 | 适用 |
| --- | --- | --- |
| **分离模式（默认）** | `Driver/<dev>/drv_<dev>.h` + `Port/port_<dev>.c/h` | 所有新项目；多板/多实现/需桩测试/复用 |
| 合并模式（仅兼容） | `Driver/<dev>/<dev>.c/h`，cfg 带 port/pin | 旧项目/极小项目，需写明理由 |

**默认分离硬规则**：

- `drv_<dev>.h` 不出现 `GPIO_TypeDef`、引脚宏、`HAL_*`
- Port 文件才 include HAL/`port_pin_map.h`，负责引脚/极性/句柄
- App 只 include `drv_<dev>.h`（+ Port 工厂声明），不碰引脚/HAL；换板只换 Port
- 工厂用静态实例，不 malloc
- 新项目默认分离；用合并模式要能一句话说明取舍

## 三、四种组合

### 组合 1：CMake + 裸机（无 GUI）

```
project/
├── CMakeLists.txt
├── cmake/arm-none-eabi.cmake
├── Core/ main.c, stm32f1xx_it.c, system_stm32f1xx.c
├── Drivers/ CMSIS, HAL
├── Port/ port_pin_map.h, port_config.h, port_board, port_delay, port_usart, port_i2c, port_<dev>.c
├── Driver/ drv_*.h（接口）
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
├── Port/ port_pin_map.h, port_config.h, port_board, port_delay, port_usart, port_i2c, port_<dev>.c
├── Driver/ drv_*.h（接口）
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
├── Port/ port_*.c/h（板级 + port_<dev>.c）
├── Driver/ drv_*.h（接口）
├── App/ app_main.c, app_*.c, app_config.h
├── Config/ startup_stm32f103xb.s
└── Docs/
```

**Keil 分组**（与目录一致）：

```
Project
├── Application   : Core/main.c, App/*.c
├── Driver          : Driver/*/*.c（如有通用逻辑；默认只有 drv_*.h）
├── Port            : Port/*.c（含 port_<dev>.c 实现）
├── Drivers       : CMSIS, HAL/StdPeriph
├── Middleware    : FreeRTOS（如用）、lvgl（如用）
└── Doc           : README（可选）
```

### 组合 4：CMake/Keil + FreeRTOS + LVGL

```
project/
├── ...
├── Driver/ drv_*.h（接口）
├── App/ app_main.c, app_tasks.c, app_*.c, app_config.h
├── Port/ port_*.c/h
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
| 引脚别名 / 描述 | `Port/port_pin_map.h` | `DHT11_DATA_GPIO_PORT`、`DHT11_DATA_GPIO_PIN` |
| 总线/地址/时序/超时 | `Port/port_config.h` | `I2C_TIMEOUT_MS`、`DHT11_TIMEOUT_MS` |
| 业务参数 | `App/app_config.h` | `TEMP_TARGET_C`、`SAMPLE_PERIOD_MS` |
| 器件实例配置 | `Port/port_<dev>.c` 的静态实例/工厂参数（默认）；合并模式才放 App 服务 | 两路 DHT11 的不同引脚 |
| 驱动模式 | 约定书/`Docs/module-boundaries.md` | 默认 Driver/Port 分离；合并模式仅兼容 |
| 事件总线 | 约定书 + `App/app_event.c/h`（如用） | 事件号、队列深度、满策略 |
| Host 测试 | `tests/host/` | 纯逻辑测试、HAL 桩 |
| 启动顺序 | `Docs/module-boundaries.md` | 板级 → 时基 → 服务 → 业务 |
| RTOS 配置 | `Middleware/FreeRTOS/FreeRTOSConfig.h` | 堆、tick、优先级 |
| GUI 配置 | `Middleware/lvgl/lv_conf.h` | 色深、显存、字体 |
| 内存预算 | `Docs/memory-budget.md` | Flash/RAM/栈/堆/缓冲 |

**禁止**：引脚别名散落到 Driver/App（应由 Port 定义；App 不引用引脚，Port 工厂内部读）；把端口/引脚打包成任何结构体（旧 `bsp_gpio_t` 也不行）；Driver 直接写死端口；Port 写业务/Driver 抽象头；Middleware 写业务；`drv_<dev>.h` 出现 HAL/引脚。

## 五、文件职责

| 目录 | 放什么 | 不放什么 |
| --- | --- | --- |
| Core | 启动、时钟、中断入口 | 业务逻辑、器件驱动 |
| Port | 引脚映射、总线、硬件延时、板级初始化、板载按键、**器件 Port 实现 + 静态工厂** | 业务规则、Driver 抽象头、器件协议语义 |
| Driver | 器件接口：对象/ops/能力；纯协议逻辑可放 `drv_<dev>.c` | 业务规则、界面、引脚宏、HAL、具体实例 |
| Middleware | FreeRTOS/LVGL/FatFS 等第三方库 | 业务代码 |
| App | app_main + 服务/业务 + 事件总线（如用） | 引脚、寄存器、裸时序 |
| UI | 界面创建与更新 | 业务计算、硬件访问 |
| Config | 启动文件、链接脚本 | 业务代码 |
| tests/host | 纯逻辑测试、HAL 桩、fake | 目标固件代码 |

**Driver 内部约定（默认分离）**：

- 一类器件一个目录：`Driver/<器件>/drv_<器件>.h`（接口），实现放 `Port/port_<器件>.c/h`
- 驱动用 C 面向对象：`struct drv_<器件>`（对象）+ `struct drv_<器件>_ops`（虚表）+ 统一入口；具体状态/引脚放 Port 派生体
- 支持多实例：Port 内静态实例数组，配置不同（引脚/地址/超时）
- `drv_<器件>.h` 不 include HAL/`port_pin_map.h`、不含 `GPIO_TypeDef`/引脚；`Port/port_<器件>.c` 才碰硬件并实现 ops + 静态工厂
- 纯协议逻辑（组帧/校验）可放 `Driver/<器件>/drv_<器件>.c`，但不得碰 HAL
- 合并模式仅旧项目兼容：`Driver/<器件>/<器件>.c/h`（cfg 带 port/pin），需约定书写明理由
- 不依赖 App/UI/Middleware；不写业务逻辑

## 六、依赖方向检查

```
app_main → App 服务/业务 → Driver（drv_*.h 接口） → Port（port_*.c 实现） → Drivers
UI → App
App/Driver → Middleware API（如 FreeRTOS/LVGL）
Middleware 不依赖 App/Driver/Port 业务
```

- `app_main` 只能 include `app_*.h`；不能 include Driver/Port 头文件
- App 业务可 include Driver 公开头；Driver 不 include Port；Port 实现 Driver ops
- 默认分离：App 只 include `drv_<dev>.h`（+ Port 工厂声明）；`drv_<dev>.h` 不 include HAL/`port_pin_map.h`；`Port/port_<dev>.c` 实现 ops
- Driver 不互相 include；需要组合时在 App 层做
- Middleware 不 include App/Driver/Port 的业务头文件
- RTOS 下总线互斥由 App 注入：Port 提供 `port_i2c_lock/unlock` 弱函数（默认空实现）

## 七、新增模块检查表

- [ ] 默认 Driver/Port 分离；合并模式有书面理由
- [ ] 分离模式：`Driver/<器件>/drv_<器件>.h`（无 HAL/引脚）+ `Port/port_<器件>.c/h`
- [ ] 引脚宏在 `Port/port_pin_map.h`；`drv_<器件>.h` 不出现 `GPIO_TypeDef`/引脚
- [ ] Port 实现使用 Port 接口，不直接写业务
- [ ] 驱动采用 C 面向对象：对象/ops + 工厂，可多实例
- [ ] 模块边界四条自检通过；启动顺序表已更新
- [ ] 可裁剪：移除该模块 `.c` 后能链接或只需桩
- [ ] 文件头、函数、变量注释齐全
- [ ] 内存预估已更新（`Docs/memory-budget.md`）
- [ ] 已加入 CMake 源文件列表 / Keil 的分组
- [ ] App 服务封装该器件，`app_main` 只调 App 接口
- [ ] 纯逻辑如可测，已加 `tests/host/test_*.c`
- [ ] 不反向依赖 App/UI
