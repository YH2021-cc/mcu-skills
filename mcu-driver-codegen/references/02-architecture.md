# 架构分层与目录

## 0. 总原则

分层不是把文件放进不同文件夹，而是**隔离变化**：

- 随硬件变的代码（bsp / HAL）
- 随芯片/器件变的代码（drivers）
- 可复用的通用能力（middleware）
- 产品业务（app）
- 核心平台库（LVGL、FreeRTOS、LwIP、FatFs）在 `middleware/<name>/`；其他外部库在 `third_party/`
- 界面（ui）
- 不含任何依赖的公共基础类型（common）

依赖只能向下；上层只通过接口调用，下层最多通过**回调/消息**向上通知。禁止越层访问。

## 1. 分层与公共基础

| 层 | 目录 | 放什么 | 不放什么 |
| --- | --- | --- | --- |
| **common** | `common/` | 无依赖的公共基础：`err.h/c`、通用编译期宏、公共纯类型 | HAL/寄存器、业务、外设实现、动态内存、任何上层 include |
| **app** | `app/` | 任务调度、命令处理、业务流程、控制策略、状态管理、模式切换、联动逻辑 | HAL/CubeMX/寄存器、UART/SPI 实例细节、芯片时序、具体引脚 |
| **middleware** | `middleware/` | 软定时器、超时管理、CRC、事件总线/发布订阅/消息队列封装、日志、参数存储、Shell、协议栈胶水、RTOS/LVGL 适配与配置；核心平台库 LVGL、FreeRTOS、LwIP、FatFs 的上游源码放 `middleware/<name>/`（不改上游） | 硬件相关寄存器/引脚、业务规则、其他外部库上游源码 |
| **drivers** | `drivers/` | 板外芯片/设备驱动：DHT11、SHT30、W25Q64、OLED、CAN 收发器等 | 具体引脚、HAL/寄存器、业务判断、界面 |
| **bsp** | `bsp/` | MCU 片上资源与板级资源：GPIO、UART、SPI、I2C、ADC、PWM、定时器、外部中断、DMA、时钟、NVIC、片内 Flash、板级初始化、引脚映射、板载 LED/按键/蜂鸣器 | 设备语义、业务逻辑、具体器件协议 |
| **third_party** | `third_party/` | 其他独立上游源码（TinyUSB、mbedTLS、外部协议栈等） | 核心平台库（放 middleware）、被随意修改的本地代码 |

补充：

- `Core/`：芯片基础启动文件（`main.c`、中断文件、系统文件）。
- `Drivers/`：厂商 HAL/CMSIS/标准库源文件（不修改）。
- `ui/`：`generated/` 生成区、`custom/` 手写区、`ui_kit/` 组件库、`lv_conf.h`；**不含 LVGL 源码**（LVGL 在 `middleware/lvgl/`）。
- `Project/`：CMake 或 MDK-ARM 构建配置，二选一。
- `docs/`：可选，放 `coding_standard.md` 等。
- `tests/`：可选，放 PC 单测/桩。

**`Drivers/`（厂商库，复数）与 `drivers/`（设备驱动，单数）不是同一个目录。**

## 2. 依赖方向

```text
app ──→ middleware（纯软件能力）
 │
 ├──→ drivers ──→ bsp ──→ 厂商库 / 寄存器
 └──→ bsp（仅板级 LED/KEY/初始化等板级接口）

ui ──→ app 对外接口 / 事件
ui ──→ middleware/lvgl

middleware ←→ third_party（适配/使用通用能力，不依赖 app/drivers/bsp）
third_party → 上游自身

app / middleware / drivers / bsp / ui → common（仅公共类型/错误码）
```

- `app` 不 include `HAL_*`、不出现 `UART_HandleTypeDef`/`GPIO_TypeDef`/寄存器。
- `app` 不关心 UART 用哪个实例、SPI 怎么收发、某个芯片怎么驱动；需要时调用 middleware/drivers 的服务接口。
- `drivers` 不写具体引脚、不写寄存器；只调用 BSP 的 GPIO/总线/延时/DMA 接口。
- `bsp` 不写设备语义/业务；只提供稳定板级资源接口。
- `middleware` 硬件无关；不依赖 `bsp`/`drivers`/`app`。
- `third_party` 不修改；对外只由 middleware/适配层暴露。
- `ui` 不直接读传感器、GPIO、DMA；不写业务规则。
- `common` 不依赖任何业务层/硬件层；只放纯类型与纯函数。

### `common` 基础层

`common/` 放所有层都可安全包含的公共基础。`err.h` 无 HAL/寄存器/业务，`err.c` 实现错误码到字符串的映射；`common` 不 include `app`/`middleware`/`drivers`/`bsp`/`third_party`/`ui`。这样 BSP 的公共头包含 `err.h` 时，不会形成“BSP 依赖 middleware”的倒置依赖。

## 3. 默认目录树

```text
ProjectName/
├── app/
│   ├── app_config.h
│   ├── app_main.c
│   └── app_<service>.c/h
├── common/
│   └── err.c/h
├── middleware/
│   ├── mw_timer.c/h
│   ├── mw_crc.c/h
│   ├── mw_event.c/h
│   ├── lvgl/             # LVGL 上游源码（不改；版本/License 可查）
│   ├── freertos/         # FreeRTOS 上游源码（其他 RTOS 同理）
│   ├── lwip/             # LwIP 上游源码
│   ├── fatfs/            # FatFs 上游源码
│   └── rtos/ 适配（按需）
├── drivers/
│   ├── dht11/dht11.c/h
│   ├── sht30/sht30.c/h
│   └── ...
├── bsp/
│   ├── board/
│   │   ├── board.c/h
│   │   ├── bsp_pin_map.h
│   │   └── bsp_config.h
│   ├── bsp_gpio.c/h
│   ├── bsp_uart.c/h
│   ├── bsp_spi.c/h
│   ├── bsp_i2c.c/h
│   ├── bsp_adc.c/h
│   ├── bsp_pwm.c/h
│   ├── bsp_tim.c/h
│   ├── bsp_exti.c/h
│   ├── bsp_dma.c/h
│   ├── bsp_flash.c/h
│   ├── bsp_clock.c/h
│   └── bsp_irq.c/h
├── Drivers/
│   ├── CMSIS/
│   └── STM32F1xx_HAL_Driver/（示例）
├── Core/
│   ├── Inc/
│   └── Src/
│       ├── main.c
│       ├── stm32f1xx_it.c
│       └── system_stm32f1xx.c
├── third_party/
│   ├── TinyUSB/
│   ├── mbedTLS/
│   └── ...              # 其他独立库；RTOS/LwIP/FatFs/LVGL 在 middleware/<name>/
├── ui/
│   ├── generated/       # 生成区：ui_init/manifest/events/widgets/screens/assets
│   │   ├── ui_init.c/h
│   │   ├── ui_manifest.json
│   │   ├── ui_events.c/h
│   │   ├── ui_widgets.c/h
│   │   ├── ui_screens/
│   │   ├── ui_assets/
│   │   └── ...
│   ├── custom/          # 手写区：生成器不覆盖
│   ├── ui_kit/          # 仅使用组件（含依赖）+ 主题 + 裁剪入口头
│   └── lv_conf.h
├── Project/
│   ├── CMake/
│   │   ├── CMakeLists.txt
│   │   └── CMakePresets.json
│   └── MDK-ARM/
│       ├── <project>.uvprojx        # 仅在 Keil/DFP 版本明确时生成
│       └── README.md                # 否则生成工程设置说明
├── tests/                  # 可选
└── docs/                   # 可选
```

## 4. BSP 与 drivers 的边界

| 对象 | 归属 | 说明 |
| --- | --- | --- |
| GPIO、UART、SPI、I2C、ADC、PWM、定时器、外部中断、DMA、时钟、NVIC、片内 Flash | BSP | 片上/板级资源 |
| 板载 LED、按键、蜂鸣器 | BSP | 板子固有 |
| DHT11、SHT30、W25Q64、OLED、外部通信模块 | drivers | 板外芯片/设备 |
| 环形缓冲、CRC、软定时器、事件总线、日志 | middleware | 与硬件无关 |
| FreeRTOS、LwIP、FatFs、LVGL | middleware/<name> | 核心平台库上游源码（不改）；适配/port 放 middleware/bsp |
| TinyUSB、mbedTLS、外部协议栈等 | third_party | 其他外部库上游源码；适配放 middleware |
| 界面屏幕、UI 组件、UI 资源、`lv_conf.h` | ui | 采用 generated/ + custom/；不含 LVGL 源码 |

**换板只改 BSP 与板级配置；换传感器只改 drivers 与对应 app 服务；换 UI 设计主要改 ui。**

## 5. BSP 多实例统一管理（摘要）

同一类外设只生成一套 `bsp_<外设>.c/h`，通过 ID 枚举和内部映射表区分实例：

```c
typedef enum {
    BSP_UART_DEBUG = 0,
    BSP_UART_MODULE,
    BSP_UART_RS485,
    BSP_UART_COUNT
} bsp_uart_id_t;

err_t bsp_uart_init(bsp_uart_id_t id, const bsp_uart_cfg_t *p_cfg);
err_t bsp_uart_transmit(bsp_uart_id_t id, const uint8_t *p_data,
                        uint16_t len, uint32_t timeout_ms);
```

- `BSP_UART_COUNT` 是实例数量；`g_uart_map[BSP_UART_COUNT]` 映射到具体硬件句柄。
- I2C、SPI、ADC、PWM、TIM、EXTI、DMA、GPIO 同样按 ID 统一管理。
- 禁止每个 UART/I2C/SPI 复制一套 `bsp_uart1.c`/`bsp_i2c2.c`。
- 每个实例独立配置引脚、时钟、DMA 通道、回调、上下文、锁。
- DMA 按实例/通道显式分配，不能只支持单个 UART 的 DMA。
- BSP 公共头不暴露 HAL/StdPeriph 句柄；实现内部用 HAL/LL/StdPeriph/寄存器。
- BSP 对外统一 `err_t`；厂商状态在 BSP 内部映射。

详见 `03-bsp.md`。

## 6. 命名/错误码/注释

- 类型使用 `snake_case_t`，结构体 tag `xxx_s`；**不再使用旧 skill 的“结构体不 typedef”规则**。
- 文件、函数、变量 `snake_case`；宏/枚举值全大写 + 模块前缀。
- 所有可失败 API 返回 `err_t`；`ERR_OK=0`，负数为错误。
- Doxygen 注释；变量/成员注释生命周期/单位/并发；函数注释写参数/返回值/线程/ISR 安全性。
- 统一写法见 `07-naming.md`、`08-comments.md`、`09-error-codes.md`。

## 7. 边界自检

- [ ] `app/` 不出现 `HAL_`/寄存器/`UART_HandleTypeDef`/具体引脚
- [ ] `drivers/` 不出现 HAL/寄存器/具体引脚；通过 BSP ID 访问资源
- [ ] `bsp/` 不出现设备协议/业务状态机；只做板级资源
- [ ] `middleware/` 不依赖 app/drivers/bsp；无硬件寄存器
- [ ] `common/` 不依赖任何上层/硬件层，无 HAL/寄存器
- [ ] `third_party/` 与 `middleware/` 下的核心平台库未被修改；版本/License 可查
- [ ] `ui/` 为 `generated/` + `custom/` 结构，不含 LVGL 源码；UI 不直接读硬件
- [ ] `Project/` 只有 CMake 或 MDK 一种
- [ ] 同一类外设只有一套 BSP 文件，按 ID 管理多个实例
