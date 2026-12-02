# 项目结构规范（按 构建 × 运行 × GUI 组合）

## 一、分层原则（参考成熟 MCU 项目）

```
app_main（主流程编排）
      │  只调 App 服务
      ▼
App 服务（app_tem_hum / app_status / app_time / app_fan …）
      │  封装 BSP，提供业务接口（如 app_tem_get）
      ▼
BSP（引脚映射 + 板级配置 + 器件驱动）
      ├─ bsp_pin_map.h   所有引脚宏
      ├─ bsp_config.h    总线/地址/时序/超时/时钟
      ├─ 基础层：bsp_delay / bsp_usart / bsp_i2c / bsp_spi
      └─ 器件层：bsp_dht11 / bsp_oled / bsp_esp8266 …
      │  只调用库函数
      ▼
Drivers（CMSIS + HAL / StdPeriph）

App 业务（app_control / app_state …）：只依赖 App 服务接口，不依赖 BSP
Middleware（FreeRTOS / LVGL / FATFS）：独立，不依赖 App/BSP 业务
```

### 各层职责

| 层 | 做什么 | 不做什么 |
| --- | --- | --- |
| app_main | 初始化顺序、周期调度、模块编排 | 直接调 BSP、include `bsp_*.h`、碰 GPIO/引脚 |
| App 服务 | 封装 BSP 能力，暴露业务接口（`app_tem_get`） | 把 BSP 类型暴露给业务层、操作寄存器 |
| App 业务 | 控制策略、状态机、业务计算 | 依赖 BSP 头文件/BSP 类型 |
| BSP | 引脚映射、总线、器件驱动、板级配置 | 写业务规则、创建业务任务、include App/UI |
| Middleware | 通用能力（RTOS、GUI、文件系统），自带移植层 | 依赖 App/BSP 业务代码 |
| UI | 基于 LVGL 建界面、刷新显示；通过 App 接口取数据 | 直接读硬件、做业务计算 |
| Core | 启动、时钟、中断入口 | 业务逻辑 |

**关键约定**：

- **app_main 不直接调 BSP**：只 include `app_*.h`，不出现 `bsp_*`、`GPIO_*`、引脚宏
- **其他 App 文件可以包含 BSP 头**：如 `app_tem_hum.c` include `bsp_dht11.h` 并封装成 `app_tem_get/app_humi_get`
- **换芯片只改对应 App 文件**：DHT11→SHT30 只改 `app_tem_hum.c`，`app_main` 与业务层不动
- **推荐业务层用 App 接口**：`app_control` 优先收 `float temp_c` 等业务值；确需 BSP 类型时不要在 `app_main` 出现
- **引脚只在 BSP**：统一放 `BSP/bsp_pin_map.h`；"引脚见 App/app_config.h" 是错误写法
- **Middleware 与任何层无关**：不 include App/BSP 头文件；只被 App 调用
- 依赖方向：`app_main → App 业务文件 → BSP → Drivers`；`UI → App`；不要反向

## 二、通用目录树

```
<project>/
├── CMakeLists.txt                # CMake 根（Keil 工程不需要）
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
├── BSP/                          # 板级基础 + 器件驱动
│   ├── bsp_pin_map.h             # 所有引脚宏（端口/引脚号）
│   ├── bsp_config.h              # 总线/地址/时序/超时/时钟
│   ├── bsp_board.c/h             # 板级初始化：统一调 MX_*（CubeMX 方法1）
│   ├── bsp_common.h              # bsp_status_t 错误码
│   ├── bsp_delay.c/h             # us/ms 延时
│   ├── bsp_usart.c/h             # 调试串口（USART1）
│   ├── bsp_i2c.c/h               # 软件/硬件 I2C 总线（含锁）
│   ├── bsp_spi.c/h
│   ├── bsp_dht11.c/h             # 器件驱动
│   ├── bsp_oled.c/h
│   └── bsp_esp8266.c/h
├── App/                          # 业务（app_main 只编排，服务封装 BSP）
│   ├── app_main.c                # 裸机入口 或 RTOS 启动（只调 app_* 服务）
│   ├── app_tasks.c/h             # RTOS 任务（如用）
│   ├── app_common.h              # app_status_t（不依赖 BSP 类型）
│   ├── app_system.c/h            # 系统初始化：app_system_init → bsp_board_init
│   ├── app_control.c/h           # 业务策略（只收业务数值）
│   ├── app_tem_hum.c/h           # 温湿度服务：封装 bsp_dht11，提供 app_tem_get
│   ├── app_status.c/h            # 状态指示服务：封装 bsp_led
│   ├── app_time.c/h              # 时基服务：封装 bsp_delay
│   └── app_config.h              # 业务参数（阈值/周期/默认模式）
├── UI/                           # GUI（如用）
│   ├── ui_init.c/h
│   ├── ui_home.c/h
│   └── ui_assets/                # 图片/字体（可选）
├── Middlewares/
│   ├── Third_Party/FreeRTOS/
│   └── Third_Party/lvgl/
├── Config/
│   ├── STM32F103C8Tx_FLASH.ld    # CMake 链接脚本
│   └── startup_stm32f103xb.s
└── Docs/
    ├── convention-sheet.md       # 工程约定书
    └── change-log.md
```

## 三、四种组合

### 组合 1：CMake + 裸机（无 GUI）

```
project/
├── CMakeLists.txt
├── cmake/arm-none-eabi.cmake
├── Core/ main.c, stm32f1xx_it.c, system_stm32f1xx.c
├── Drivers/ CMSIS, HAL
├── BSP/ bsp_pin_map.h, bsp_config.h, bsp_delay, bsp_usart, bsp_i2c, bsp_*.c/h（器件）
├── App/ app_main.c, app_*.c（服务/业务）, app_config.h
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
├── BSP/ bsp_pin_map.h, bsp_config.h, bsp_delay, bsp_usart, bsp_i2c, bsp_*.c/h（器件）
├── App/ app_main.c（创建任务）, app_tasks.c, app_*.c（服务）, app_config.h
├── Middlewares/ Third_Party/FreeRTOS/（含 FreeRTOSConfig.h）
├── Config/
└── Docs/
```

### 组合 3：Keil + 裸机（无 GUI）

```
project/
├── MDK-ARM/ <project>.uvprojx
├── Core/ main.c, it.c, system_stm32f1xx.c
├── Drivers/
├── BSP/ bsp_pin_map.h, bsp_config.h, bsp_*.c/h（基础 + 器件）
├── App/ app_main.c, app_*.c（服务/业务）, app_config.h
├── Config/ startup_stm32f103xb.s
└── Docs/
```

**Keil 分组**（与目录一致）：

```
Project
├── Application   : Core/main.c, App/*.c
├── BSP           : BSP/*.c（基础 + 器件）
├── Drivers       : CMSIS, HAL/StdPeriph
├── Middlewares   : FreeRTOS（如用）、lvgl（如用）
└── Doc           : README（可选）
```

### 组合 4：CMake/Keil + FreeRTOS + LVGL

```
project/
├── ...
├── App/ app_main.c, app_tasks.c, app_*.c（服务）, app_config.h
├── BSP/ bsp_pin_map.h, bsp_config.h, bsp_*.c/h（基础 + 器件）
├── UI/ ui_init.c/h, ui_home.c/h, ui_assets/
├── Middlewares/
│   ├── Third_Party/FreeRTOS/
│   └── Third_Party/lvgl/（含 lv_conf.h、lvgl.h）
└── Config/
```

LVGL 的 `lv_conf.h` 放在 `Middlewares/Third_Party/lvgl/` 或 `Config/`，**只维护一份**；它属于 Middleware 配置，不污染 App/BSP。

## 四、配置归属

| 配置 | 放哪 | 例子 |
| --- | --- | --- |
| 引脚宏 | `BSP/bsp_pin_map.h` | `DHT11_DATA_PORT`、`DHT11_DATA_PIN` |
| 总线/地址/时序/超时 | `BSP/bsp_config.h` | `I2C_TIMEOUT_MS`、`DHT11_TIMEOUT_MS` |
| 业务参数 | `App/app_config.h` | `TEMP_TARGET_C`、`SAMPLE_PERIOD_MS` |
| RTOS 配置 | `Middlewares/.../FreeRTOSConfig.h` | 堆、tick、优先级 |
| GUI 配置 | `lv_conf.h` | 色深、显存、字体 |

**禁止**：引脚宏出现在 `App/`；`app_main` include `bsp_*.h` 或直接调 BSP；App 服务把 BSP 类型暴露给业务层；BSP include `app_config.h` 里的业务参数。

## 五、文件职责

| 目录 | 放什么 | 不放什么 |
| --- | --- | --- |
| Core | 启动、时钟、中断入口 | 业务逻辑、器件驱动 |
| BSP | 引脚映射、总线、板级配置、器件驱动 | 业务规则、界面、任务创建 |
| App | app_main（编排）+ App 服务（封装 BSP）+ 业务（策略/状态机） | 引脚、寄存器、裸时序、BSP 类型外泄 |
| UI | 界面创建与更新 | 业务计算、硬件访问 |
| Middlewares | 第三方库 | 自行修改其源码（除配置） |
| Config | 链接脚本、启动文件 | 业务代码 |

**App 内部约定**：

- `app_main.c`：只 include `app_*.h`，负责初始化顺序与周期调度，**不 include 任何 BSP 头**
- `app_<对象>.c/h`：可 include BSP 公开头并封装（`app_tem_hum.c` → `bsp_dht11.h`，对外 `app_tem_get`）
- `app_control.c` 等业务文件：可 include BSP 头，但推荐只收业务数值（`float temp_c`）
- App 头文件尽量不暴露 BSP 类型；BSP 类型只在 App 实现文件内部使用

**BSP 内部约定**：

- 基础驱动：`bsp_delay` / `bsp_usart` / `bsp_i2c` / `bsp_spi` / `bsp_common`
- 器件驱动：`bsp_<器件>`（`bsp_dht11` / `bsp_oled` / `bsp_esp8266`）
- 器件驱动通过基础层访问硬件（`bsp_i2c_write`、`bsp_delay_us`），不直接写寄存器
- 共享总线锁放在 `bsp_i2c` / `bsp_spi`

## 六、依赖方向检查

```
app_main → App 业务文件 → BSP → Drivers
UI  → App（消息/回调）
App → Middleware（RTOS/GUI API）
BSP 内部：器件驱动 → 基础驱动；bsp_board → MX_*（CubeMX）
```

- CubeMX 工程：`app_main_init` → `app_system_init` → `bsp_board_init` → `MX_*`；`main.c` 只保留 `HAL_Init` / `SystemClock_Config`

- `app_main` 只能 include `app_*.h`，**不能** include `bsp_*.h`
- 其他 App 文件（`app_tem_hum.c` 等）可以 include BSP 公开头并封装
- App 头文件尽量不暴露 BSP 类型（避免业务层被迫依赖 BSP）
- `BSP` 可以 include `Drivers`，不能 include `App`/`UI`，也不 include Middleware
- `Middleware` 不 include App/BSP 的业务头文件
- 器件驱动之间不互相 include；需要组合时在 App 层做
- RTOS 下总线互斥由 App 注入：BSP 提供 `bsp_i2c_lock/unlock` 弱函数（默认空实现），App 在初始化时绑定信号量

## 七、新增模块检查表

- [ ] `BSP/bsp_<module>.c/h` 已建
- [ ] 引脚宏写在 `BSP/bsp_pin_map.h`，不写死在 .c
- [ ] `bsp_<module>.h` 提供 Init/Read/Control 最小接口
- [ ] 新建对应 App 业务文件 `App/app_<对象>.c/h`（可 include BSP 公开头，封装 `app_<对象>_<动作>`）
- [ ] `app_main` 只 include `app_*.h`，不直接调 BSP、不 include BSP 头
- [ ] App 头文件尽量不暴露 BSP 类型（用 `app_status_t` 与业务结构体）
- [ ] app_main / 业务模块没有出现引脚宏/GPIO 操作
- [ ] 已加入 CMake 源文件列表 / Keil 的 BSP 分组
- [ ] 初始化在 `app_main`（裸机）或任务（RTOS）里调用
- [ ] 头文件保护、Doxygen 注释齐全
- [ ] 不反向依赖 App/UI
