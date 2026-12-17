---
name: mcu-driver-codegen
description: 按需求、硬件选型、功能拆解、硬件搭建与 UI设计文档（GUI 项目），生成完整的 MCU 工程代码与工程配置。先按固定顺序确认：裸机/RTOS（RTOS 必须选定 LTS 版本）、HAL/标准库、GUI（需要时优先读取 UI 设计中的 LVGL 版本与 UI 来源）、空项目/CubeMX 工程、CMake/ARM-MDK；始终生成 DEBUG 与 RELEASE。按 app / common / middleware / drivers / bsp / third_party / ui 分层，BSP 统一管理 GPIO、UART、SPI、I2C、ADC、PWM、定时器、外部中断、DMA、时钟、NVIC、片内 Flash、板级初始化与引脚映射，支持多实例按 ID 统一管理；驱动与上层使用统一 err_t、OOP、状态机、命名/注释规范，并做代码审查与防御性编程自检。
disable: false
disable-model-invocation: false
---

# MCU 工程代码生成

## 0. 适用与边界

从已有的**需求文档、硬件选型、功能拆解、硬件搭建文档、UI设计文档（GUI 项目）**出发，生成可编译的 MCU 工程代码。本 skill 不重做需求分析、器件选型、功能拆解、UI 设计和引脚分配；若这些文档之间冲突，停止并向用户确认。

**硬性门槛：前置问题没有问完、约定书没有确认，不写代码。**

## 1. 前置工作（按顺序问，不能跳）

### 1.1 先问运行方式

1. **裸机**还是 **操作系统（RTOS）**？
2. 若选 RTOS：列出常用 RTOS，让用户选择；再列出**当前官方 LTS 版本**让用户选择。必须 LTS，不要默认最新非 LTS 版本（如 FreeRTOS LTS、Zephyr LTS、RT-Thread LTS；版本以官方发布页/本地安装为准）。
3. 无论裸机还是 RTOS，都要生成 **DEBUG** 和 **RELEASE** 两套构建配置；两套都必须可编译。

### 1.2 再问底层库

根据硬件选型中的 MCU 判断 HAL/标准库支持情况：

| MCU 支持情况 | 处理 |
| --- | --- |
| HAL 和标准库都支持 | 询问用户用 HAL 还是标准库，并记录 |
| 只支持 HAL | 默认 HAL，告知用户 |
| 只支持标准库 | 默认标准库，告知用户 |
| 两者都不支持/不确定 | 停止，要求用户确认底层库或提供官方库 |

已有 CubeMX 工程若已使用某套库，优先沿用；不要让同一个工程混用 HAL 与标准库。

### 1.3 读取 UI 设计（GUI 项目）

先从需求文档判断是否需要 GUI：

- 不需要：默认不使用，不询问 LVGL，不生成 `ui/`。
- 需要：
  1. 若已有 `<系统>UI设计文档.md`/`docs/ui/`，直接读取其中的 LVGL 版本、UI 来源、屏幕卡、设计 token、事件/资源/性能契约，以及 **`docs/ui/ui-spec.json`**；如果已由用户锁定版本，**这些信息不重复问**。
  2. **组件库/UI 实现前必须让用户选择 LVGL 8.x 还是 9.x**（如果 UI 设计文档还没锁定）：不允许按“常见版本”默认选择；用户未选就停在这里。选中后只使用 `assets/ui_kit/v8/` 或 `assets/ui_kit/v9/`，两套独立，禁止混用或一份代码里用 `#if` 双版本。
  3. 若 GUI 项目但缺少 UI设计文档：停止并要求先完成 `stages/04-mcu-lvgl-ui-design`；只有用户明确只跑代码生成时才按原来的方式补问 LVGL 版本/UI 来源。
  4. UI 生成区放 `ui/generated/`、手写区放 `ui/custom/`；`lv_conf.h` 放 `ui/`。**LVGL 源码不放 `ui/`**，统一放 `middleware/lvgl/`。
  5. 组件库按用户版本**只复制 `ui-spec.json.components` 中的组件**（含依赖闭包）到 `ui/ui_kit/`，未使用组件不得生成；`ui/generated/ui_manifest.json` 从 `ui-spec.json` 派生并核对；主题用 `ui_theme_set_mode()` 运行期切换，详见 `references/19-ui-kit.md`。
  6. 采用 GUI Guider 风格的 `generated/` + `custom/` 目录与“屏幕 → 控件 → 回调”组织方式；生成区不手改，custom 区不覆盖。不得直接使用其非免费工具或复制其受限产物。

### 1.4 再问项目形态与库来源

- **空项目**：HAL/标准库/RTOS/LVGL 等先从官方来源或本机获取；记录版本、来源、License；获取失败就让用户提供，并给出建议版本。不得伪造下载结果。
- **第三方库必须裁剪（下载后立即执行）**：只保留当前工程实际编译/链接所需的源文件和头文件，以及 `LICENSE`/`README`/版本标识；删除 examples、demos、tests、docs、未用平台/架构/外设/组件源码、示例配置和 CI/IDE 工程文件。**不得保留完整库后只靠构建脚本排除。** 基于链接 map 的已用对象 + 编译器依赖收集保留文件，生成 `docs/library-prune.json`，用 `scripts/check_libraries.py --project-root .` 校验；“只保留使用到的文件”是交付条件，不是可选优化。只保留当前固件真正链接/包含的文件；如需回退，重新下载官方包，不在工程里留整库。
- **CubeMX 或类似已有工程**：复用已有 `Core/`、`Drivers/`、`.ioc` 生成文件；不要让用户重做；FreeRTOS/LVGL 等由用户提供或确认来源。
- 只修改生成范围，不覆盖 CubeMX 已生成且不属于本次范围的文件。

### 1.5 最后问构建方式

让用户选择 **CMake** 或 **ARM-MDK（Keil）**：

- CMake：`Project/CMake/CMakeLists.txt` + `CMakePresets.json`，不生成 `Project/MDK-ARM/`
- ARM-MDK：`Project/MDK-ARM/<project>.uvprojx`，不生成 `Project/CMake/`

同时确认：

- **C 标准**：默认 C99；只有工具链/现有工程明确支持并需要时才用 C11（`_Static_assert`/`_Alignas` 不能无条件假设可用）。
- **Keil 工程策略**：能确认 Keil/DFP/器件包版本才生成 `.uvprojx`；否则生成 `Project/MDK-ARM/README.md`（按 `assets/keil-setup-template.md`），不得伪造打不开的工程。
- `switch/default` 策略：普通 switch 默认 `default`；状态枚举是否用 `-Wswitch` 省略 default，要写入约定书并配套入口范围检查。
- 两者都要有 DEBUG/RELEASE。具体见 `references/01-prework.md`、`references/14-build.md`。

## 2. 读取输入与检测现状

读取：

- 人读文档：需求文档、硬件选型清单、功能拆解文档、硬件搭建文档、UI 设计文档/屏幕卡。
- 机器可读 sidecar（优先）：
  - `specs/requirements.json`（R-*）
  - `specs/bom.json`（HW-*、用户确认的平台）
  - `specs/modules.json`（M-*、SIG-*、T-*）
  - `specs/pinmap.json`（PA-*、引脚/核验）
  - `docs/ui/ui-spec.json`（GUI：屏幕、组件、事件、数据绑定）
- 生成前运行对应阶段校验脚本；输入缺失、ID 冲突或平台未确认时停止，不凭记忆补。
- 代码生成前先产出 `docs/codegen-plan.json`（模板 `assets/codegen-plan.template.json`）：模块 ID→文件、需求→模块、引脚→文件、库版本/来源、构建配置、UI 组件子集。用户确认该计划后再写代码。非 GUI 项目把 `ui.enabled` 设为 `false`、`ui.components` 置空，`inputs.ui_spec` 可留空。

同时检测现有工程：

- 是否存在 `.ioc`、`Core/`、`Drivers/`、CMake/MDK 工程、`third_party/`、已有 `app/common/middleware/drivers/bsp/ui`
- 现有工程使用的库、RTOS、GUI、构建方式
- 已有代码的命名/错误码/注释风格（已有项目优先保持一致；若与本文规范冲突，先向用户确认是否迁移）

**引脚与实例以硬件搭建文档为准，不擅自改变。** 输出“模块 → 文件 → 引脚/实例 → 依赖”的清单供确认。

## 3. 工程约定书与目录

先输出《工程约定书》（模板见 `assets/convention-sheet.md`），至少包含：

- 前置问题答案：裸机/RTOS + LTS 版本、HAL/标准库、GUI + LVGL 版本 + UI 来源、空项目/CubeMX、CMake/ARM-MDK、DEBUG/RELEASE
- C 标准（默认 C99）、Keil/DFP 是否足以生成 `.uvprojx`、状态枚举 switch 策略
- MCU、时钟、引脚表、外设/总线实例、DMA 资源
- 目录树
- 命名、注释、`err_t`、OOP/状态机策略
- 第三方库版本/来源/License
- 构建配置与验证方式

用户确认后才生成代码。

### 目录树（默认）

```text
ProjectName/
├── app/                    # 只放产品业务、流程、状态管理
│   ├── app_config.h
│   ├── app.h
│   └── app_main.c
├── common/                 # 公共基础：err.h/err.c、纯类型；不依赖任何上层
├── middleware/             # 硬件无关可复用组件、适配与核心平台库源码
│   ├── lvgl/               # LVGL 上游源码（不改；按当前链接/包含依赖裁剪；保留版本/License）
│   ├── freertos/           # FreeRTOS 上游源码（其他 RTOS 同理）
│   ├── lwip/               # LwIP 上游源码
│   ├── fatfs/              # FatFs 上游源码
│   └── ...
├── drivers/                # 板外芯片驱动（DHT11、SHT30、W25Q64…）
├── bsp/                    # 片上资源与板级资源
│   ├── board/              # 板级初始化
│   │   ├── board.c
│   │   ├── board.h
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
├── Drivers/                # 芯片厂商 HAL/CMSIS/启动支持（不修改）
├── Core/                   # CubeMX/启动基础：main、it、system
├── third_party/            # 其他独立外部库源码（TinyUSB/mbedTLS 等；核心平台库放 middleware/；同样按依赖裁剪）
├── ui/                     # UI 生成区、手写区、组件库与 UI 配置
│   ├── generated/          # 生成区：不手改，可重新生成
│   │   ├── ui_init.c/h
│   │   ├── ui_manifest.json
│   │   ├── ui_events.c/h
│   │   ├── ui_widgets.c/h
│   │   ├── ui_screens/
│   │   ├── ui_assets/
│   │   └── ...
│   ├── custom/             # 用户手写区：生成器不覆盖
│   ├── ui_kit/             # 仅使用组件（含依赖）+ 主题 + 裁剪后的 ui_kit.h
│   └── lv_conf.h
├── Project/                # 二选一：CMake 或 MDK-ARM
│   ├── CMake/CMakeLists.txt + CMakePresets.json
│   └── MDK-ARM/<project>.uvprojx 或 README.md
├── tests/                  # 可选，PC 单测/桩
└── docs/                   # 可选：coding_standard.md 等
```

- `app/`：业务任务、命令处理、业务流程、控制策略、状态管理、模式切换、联动；不碰 HAL/CubeMX/寄存器、不关心 UART 实例/SPI 引脚/芯片时序。
- `common/`：不含任何业务/硬件依赖的公共基础：`err.h/err.c`、纯类型、编译期辅助；任何层都可以包含它，它不能反向包含任何层。
- `middleware/`：软定时器、超时管理、CRC、事件总线、发布订阅、队列封装、日志、参数存储、Shell、协议栈胶水、RTOS/LVGL 适配与配置，以及核心平台库 `middleware/lvgl/`、`middleware/freertos/`、`middleware/lwip/`、`middleware/fatfs/` 的上游源码；**硬件无关**。
- `drivers/`：板外芯片/设备的读写协议与芯片时序；**不写具体引脚、不写业务判断**。
- `bsp/`：GPIO、UART、SPI、I2C、ADC、PWM、定时器、外部中断、DMA、板级初始化、引脚映射、时钟树、NVIC、片内 Flash、板载 LED/按键/蜂鸣器；**不写设备语义、不写业务**。
- `third_party/`：其他独立外部库上游源码（TinyUSB、mbedTLS、外部协议栈等；核心平台库放 `middleware/<name>/`），不修改，保留 LICENSE 与版本；**只保留当前固件实际链接/包含的文件**。
- `ui/generated/`：UI 生成区（`ui_init`、屏幕、事件、清单、资源），不手改、可重新生成；`ui/custom/` 是手写区，生成器不覆盖；`ui/ui_kit/` 是只含使用组件（含依赖）的裁剪组件库。
- `ui/`：界面创建与更新、UI 素材/配置；只调 app 公开接口/消息，不直接读传感器/寄存器。
- `Core/`：启动、系统、中断入口；`main` 只做最小初始化并进入 app。
- `Drivers/`：厂商库，不修改；`Drivers/` 与 `drivers/` 不是同一个目录。
- `Project/`：CMake 与 MDK 二选一，不能同时存在。

### 依赖方向

```text
app → middleware / drivers / bsp（仅板级接口）
drivers → bsp
bsp → 厂商库/寄存器
middleware →（无硬件依赖；可使用 third_party 的通用能力，但不得依赖 app/drivers/bsp）
ui → app 对外接口 + middleware/lvgl
third_party → 上游自身
app / middleware / drivers / bsp / ui → common（仅公共类型/错误码）
```

**禁止越层**：`app` 不出现 `HAL_*`/寄存器/`UART_HandleTypeDef`；`drivers` 不出现引脚和外设寄存器；`bsp` 不写“显示什么/何时显示/业务状态机”；`middleware` 不依赖 `bsp`/`drivers`/`app`。

## 4. BSP 生成规则（多实例 + 统一资源接口）

BSP 是“这块板子上有什么、接在哪、时钟/中断/DMA/总线怎么用”，不是每个外设一份独立 BSP。

**统一 ID 管理**：同一类外设只生成一套 `bsp_xxx.c/h`，通过枚举 ID 映射到不同实例/硬件句柄；不要把 UART1/UART2 写成一堆 `bsp_uart1.c`/`bsp_uart2.c`。示例：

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

实现内部用 `g_uart_map[BSP_UART_COUNT]` 映射到具体实例；UART/I2C/SPI/ADC/PWM/TIM/EXTI/DMA/GPIO 都按资源 ID 管理。必须支持：

- 多 UART / 多 I2C / 多 SPI / 多 DMA 通道，各自独立配置、独立回调/上下文
- 每个实例的引脚、时钟、DMA、优先级来自 `bsp/board/bsp_pin_map.h` / `bsp_config.h`
- 板载 LED/按键/蜂鸣器归 BSP；板外芯片归 `drivers/`
- 片内 Flash 归 BSP；外部 Flash 芯片归 drivers
- BSP 公共头不暴露 HAL/StdPeriph 句柄/寄存器类型；只包含 `common/err.h` 与标准类型；内部实现可调用 HAL/LL/StdPeriph/寄存器
- BSP 对外统一 `err_t`，厂商状态在 BSP 内部映射，不让 `HAL_StatusTypeDef` 泄漏到上层
- **多实例按 ID 统一管理**，而不是每个实例一套重复 BSP；DMA 也要按实例/通道显式配置，不能只支持一个 UART 的 DMA
- 不依赖厂商专属初始化钩子文件；时钟、中断、DMA、引脚初始化由 BSP 的 `bsp_clock`/`bsp_irq`/`bsp_dma`/`bsp_board` 组织

详见 `references/03-bsp.md`。

## 5. 驱动生成规则（drivers）

驱动只负责“某个具体芯片/外设怎么读写”：初始化、读、写、命令、时序、错误处理；**不出现具体引脚、HAL/寄存器、业务判断**。

- 通过 BSP 的 ID/句柄访问 GPIO、延时、I2C、SPI、UART、DMA；不直接写 GPIO/寄存器。
- 对接上暴露语义化接口，例如：
  ```c
  typedef struct { uint8_t humi_int; ... } dht11_data_t;
  err_t dht11_read(dht11_dev_t *p_dev, dht11_data_t *p_out);
  ```
- 需要多实例时使用 OOP：`typedef struct dht11_dev_s dht11_dev_t;`、构造/初始化返回 `err_t`；实例由调用方静态持有，**禁止堆分配**。
- 回调必须带 `void *p_ctx`；回调在哪个上下文执行（ISR/任务/主循环）必须写进注释。
- `ops` 表用 `static const`；简单单实现不要强套多态。
- 引脚/ID 属于 BSP 配置，不作为驱动内部常量；换板不重写驱动。
- 统一返回 `err_t`；失败路径清理资源；不吞错误。
- 驱动头文件不出现 `HAL_*`、`GPIO_TypeDef`、寄存器地址、具体引脚号。

详见 `references/04-drivers.md`。

## 6. middleware / third_party / app / ui

- `middleware/`：自己写的通用能力与第三方适配/配置，并包含 `middleware/lvgl/` 的 LVGL 上游源码；硬件无关。可包含 CRC、环形缓冲、软定时器、事件总线、日志、Shell、参数存储等；`err` 放 `common/`。事件总线规则见 `references/17-event-bus.md`。
- `third_party/`：其他独立外部库源码（TinyUSB、mbedTLS、外部协议栈等）；LVGL、FreeRTOS、LwIP、FatFs 等核心平台库放 `middleware/<name>/`。两者都**不改上游**；记录版本/来源/License；升级整包替换。规则见 `references/16-third-party.md`。
- `app/`：只实现产品要做什么；任务编排、命令、业务流程、控制策略、状态管理。不得直接操作 HAL/CubeMX/寄存器。
- `ui/`：采用 `ui/generated/` + `ui/custom/` 的 GUI Guider 风格结构；生成区不手改，手写区由 custom 保存；`ui/ui_kit/` 只保留实际使用组件（含依赖），未使用组件不得复制/生成；`lv_conf.h` 在 `ui/`；UI 只调用 app 对外接口/消息，不直接访问传感器、GPIO、DMA。
- `main`：只做最小系统/板级初始化 + app 入口；是否 RTOS 由前置问题决定。

## 7. C 代码规范（生成时必须遵守）

### 7.1 命名与类型（以 `references/07-naming.md` 为准）

- 文件、函数、变量：`snake_case`；类型：`snake_case_t`；宏/常量/枚举值：全大写 + 模块前缀。
- 结构体采用 `typedef struct xxx_s { ... } xxx_t;`；不透明句柄用 `typedef struct xxx_s xxx_t;`。
- 模块前缀贯穿对外符号；`g_` 全局、`s_` 文件级静态、`p_` 指针、`own_` 所有权、`out_` 出参、`io_` 输入输出、`_cb`/`_handler` 回调、`is_/has_/can_` 布尔谓词。
- 缓冲区和容量成对命名：`p_buf` + `len`/`cap`；单位进名字：`_ms`、`_us`、`_x100`。
- 禁止拼音、无意义缩写、标准库/编译器保留名、魔法数字；同一概念只用一个词。

### 7.2 注释（以 `references/08-comments.md` 为准）

- 文件头 Doxygen：`@file/@brief/@details/@note/@author/@version/@date`。
- 函数头写契约：`@param[in]`/`@param[out]`/`@retval`/线程与 ISR 安全性/前置条件/单位。
- 结构体成员、宏、变量写意图/单位/生命周期/并发归属；行内只解释“为什么”。
- 使用 `TODO/FIXME` 并带版本/原因；禁止过时注释。

### 7.3 统一错误码（以 `references/09-error-codes.md` 为准）

- 所有可失败函数返回 `err_t`；`ERR_OK == 0`，负数为错误；禁止裸 `int/-1`/`bool` 混用。
- 模块错误按区间分段（通用、UART、I2C、SPI、CAN、Flash/EEPROM、协议、GPIO/ADC/PWM/TIM/DMA/EXTI 等）。
- **统一错误码** `common/err.h` 不 include HAL；BSP 内部把 HAL/Std 状态映射为 `err_t`，公共 API 不泄漏厂商错误类型。
- 每个返回 `err_t` 的调用必须检查；明确忽略时写 `(void)` 并说明理由。
- 失败路径资源释放与成功路径对称；错误原样传播，不吞根因。

### 7.4 OOP（以 `references/05-oop.md` 为准）

- 多实例先做“对象化”：状态放对象、函数接收 `self`、不用文件级 static 存可变状态；**多实例不等于虚表**。多实现/运行期替换才考虑 ops；单一实现即使多实例也直接函数调用。单一实现/硬实时不为了模式而模式。
- 依赖倒置：业务依赖“显示/读写/存储”的能力接口，不依赖具体 LCD/OLED/EINK 实现；不要在业务层用 `screen_type` 分支。C 的封装/继承/多态分别用 struct+static/opaque、首成员 base、ops 表实现；但差异会损坏数据时不要强行统一接口。
- 接口/ops 表在构造/初始化时绑定且为 `const`；接口函数调用前判空；向下转型用类型枚举/魔数/ops 哨兵检查；Debug 可加断言，不能裸转换。
- 结构体成员按对齐排序（大成员在前），用 `sizeof` 核实；DMA/寄存器结构体按硬件/ABI 要求显式对齐；接口/插件/多硬件变体适合 OOP，简单工具/热路径/极小 MCU 不要过度抽象。
- 状态放对象句柄；`static const` ops 表；回调带 `p_ctx`；不透明句柄要配合静态对象池/调用方存储。
- `init/deinit` 幂等；初始化失败按 LIFO 顺序回滚；调用方先 `= {0}`；禁止返回未初始化对象。
- 禁止 `malloc/free`（MCU 路径）；禁止递归；对象池要有 `in_use`/代次/越界检查。
- 继承仅在必要时用首成员；向上转型用 `&obj.base`；向下转型必须校验 `ops`；`container_of` 注意对齐、空指针、GNU 扩展。文章的三层首成员继承示例可用，但需类型层次真实稳定并逐层验证；默认优先组合。
- 所有权必须明确：borrowed/deep copy/transferred；异步 DMA 缓冲区生命周期写进接口注释。
- 并发：优先单一所有者任务；ISR 只投递；不要在 ISR 获取 mutex；共享变量 `volatile` + 临界区；文档写清线程/ISR 安全性。
- 设计模式克制：State/Strategy/Observer/Command 按需；固定订阅槽；禁止 Singleton 全局；先考虑普通函数/switch/结构体。

### 7.5 状态机（以 `references/06-state-machine.md` 为准）

- 写代码前先画状态图，列全状态（State）、事件（Event）、转换（Transition）、动作和失败路径。
- 状态少、每个状态只几行动作：`enum + switch`；转移多/规则密集：状态表；每状态内部复杂/多实例/多人维护：状态模式；横切事件多/有层级：HSM。
- switch：所有转移走统一出口、公共事件前置；状态变量不对外暴露；`default` 与 `-Wswitch` 的取舍要在规范中固定（不写 default 时必须有入口范围检查）。
- 状态表：稀疏用转移列表；通配行放表尾、写清“从上到下命中即停”；entry/action 表判空；表/状态对象加 `const`；停留期行为用 do 表或外部任务。函数指针与表可结合：表管转移、函数指针管 Entry/Run/Exit 行为。
- 状态模式：handler 只返回下一状态，dispatch 统一完成退出→切换→进入；状态指针只在模块内部，日志/协议/存储用整数 id；必要时校验状态指针。
- HSM：状态多/共享事件/需要父子层级时使用；事件向父状态冒泡；同级子状态切换时共同父状态不应退出再进入；5～6 个状态不要过度设计。
- 事件用事件队列（中断入队、主循环按序出队），不要用单个全局变量承接异步事件。
- 状态机有“历史”：同一事件在不同当前状态结果不同；测试覆盖每个状态×事件×转移，硬件操作可注入 Mock。
- 不在 OnEntry/OnExit 中立即切换；状态爆炸时拆分状态机/子状态机；不是所有变化都该成为状态（正交标志用 bool）。
- 四条不变量：转移单出口、表/状态对象 const、状态对外用整数、转移记录环形缓冲。
- 不要凭代码行数判断性能；DWT/周期测量要写清优化等级、事件位置、Flash 等待、measurement 范围；ROM 按符号比较 `.text`/`.rodata`。

## 8. DEBUG / RELEASE 与构建

无论裸机还是 RTOS，生成两套配置：

- DEBUG：优化 `-Og`/`-O0`，保留调试信息，`DEBUG=1`，断言/日志可打开。
- RELEASE：优化 `-Os`/`-O2`，`NDEBUG`/`RELEASE=1`，关闭调试输出，保留必要错误记录。
- 两套都必须能编译通过；不要只给用户一套。
- 构建二选一：
  - CMake：`Project/CMake/` + `CMakePresets.json`，不生成 `Project/MDK-ARM/`
  - ARM-MDK：`Project/MDK-ARM/`，不生成 `Project/CMake/`
- C 标准默认 C99；C11 必须经约定书确认工具链/工程支持，不默认使用 `_Static_assert`/`_Alignas`。
- ARM-MDK：确认 Keil/DFP/器件包版本才生成 `.uvprojx`；否则生成 `Project/MDK-ARM/README.md`（`assets/keil-setup-template.md`），不伪造工程。
- 源文件、启动文件、链接脚本、芯片库、include 路径、宏定义必须完整；CMake 和 MDK 不能同时存在。
- 核心平台库 LVGL/FreeRTOS/LwIP/FatFs 等放 `middleware/<name>/`；其他独立外部库放 `third_party/`；`ui/lv_conf.h` 作为 UI 配置。
- 生成后编译：`-Wall -Wextra`，目标 **0 警告**；建议 `-Werror`。看 map 评估 Flash/RAM。
- 必须有代码审查和防御式编程自检；没有编译/板级实测证据，不能声称“已在硬件验证”。

详见 `references/12-rtos.md`、`references/13-gui.md`、`references/14-build.md`。

## 9. 自检与交付

生成完成后按以下顺序自检：

1. **分层与契约**：`app` 无 HAL/寄存器；`drivers` 无引脚/寄存器；`bsp` 无设备语义/业务；`middleware` 硬件无关；`common` 无上层依赖；`ui` 不越层；`ui/ui_kit/` 只含 `ui-spec.json`/`ui_manifest.json` 中的使用组件（含依赖）与裁剪后的 `ui_kit.h`；**第三方库只保留当前固件实际链接/包含的文件，`docs/library-prune.json` 存在且通过 `scripts/check_libraries.py --project-root .`**；运行 `assets/check_layers.cmd` 与 `scripts/check_codegen.py --project-root . --check-files`，并按 `references/18-module-boundaries.md` 检查模块边界。
2. **资源**：BSP UART/I2C/SPI/DMA/ADC/PWM/TIM/EXTI 多实例 ID 映射完整；没有只支持单个实例的遗留接口。
3. **错误与防御**：所有 `err_t` 调用都处理；指针/长度/容量检查；无 malloc/递归；无未初始化状态；ISR 安全。
4. **状态机**：状态图/事件表/转移表齐全；无入口/出口立即切换；switch/default 策略与约定书一致；有默认安全态。
5. **命名/注释**：`_t`、前缀、单位、指针所有权、Doxygen、行内“为什么”齐全。
6. **构建**：C 标准按约定书（默认 C99）；DEBUG/RELEASE 都能编译；0 警告；CMake/MDK 不混用；Keil 未确认版本时使用 README 而不是伪造 `.uvprojx`；源文件/启动/链接/宏/include 完整；GUI 项目定义 `APP_USE_GUI=1` 且启动顺序为 BSP/LVGL port → `ui_init` → `app_init`。
7. **测试**：host 测试（启用时）覆盖状态机历史/路径；Fake/Mock 未编进固件；输出 `docs/memory-budget.md` 或用模板记录 map 预算。
8. **审查**：用 `references/10-code-review.md` 和 `references/11-defensive-programming.md` 过一遍，列出未满足项。
9. **报告**：列出生成文件树、`docs/codegen-plan.json` 的模块→文件→引脚/库映射、库版本/来源/License、第三方库裁剪清单 `docs/library-prune.json`（保留/移除数量）、构建命令、测试结果、未验证的硬件假设。

## 10. 参考文件

- `references/01-prework.md`：前置问答、RTOS/LTS、HAL/标准库、GUI、项目形态、构建
- `references/02-architecture.md`：分层、目录、依赖、app/common/middleware/drivers/bsp/third_party/ui 边界
- `references/03-bsp.md`：BSP 资源 ID、多实例 UART/I2C/SPI/DMA/ADC/PWM/TIM/EXTI、时钟/NVIC/Flash、板级初始化
- `references/04-drivers.md`：设备驱动、DHT11 示例、无引脚依赖、回调、句柄、错误处理
- `references/05-oop.md`：C 面向对象、生命周期、ops、继承、所有权、并发、模式与抽象克制
- `references/06-state-machine.md`：FSM/HSM/表驱动/状态模式选择、事件队列、禁止立即切换
- `references/07-naming.md`：命名、类型、指针、所有权、枚举、宏、文件/头文件保护
- `references/08-comments.md`：Doxygen、函数契约、变量/行内/TODO 注释
- `references/09-error-codes.md`：统一 `err_t`、错误区间、HAL 映射、检查规则
- `references/10-code-review.md`：代码审查通用规则与快速自检
- `references/11-defensive-programming.md`：防御式编程规则与 UB/并发/存储检查
- `references/12-rtos.md`：RTOS 选择、LTS、任务/队列/ISR、静态分配、单一所有者
- `references/13-gui.md`：LVGL 版本/UI 来源、`ui/generated` + `ui/custom` 结构、GUI Guider 风格、线程约束
- `references/14-build.md`：CMake/ARM-MDK、C99/C11、DEBUG/RELEASE、CMakePresets、Keil 工程策略、源文件/库/启动/链接
- `references/15-host-testing.md`：PC 桩、Fake/Mock、状态机历史/路径覆盖、纯逻辑测试
- `references/16-third-party.md`：third_party 版本/来源/License、不得修改、patch 规则
- `references/17-event-bus.md`：事件定义、发布订阅、ISR 投递、队列满策略、固定订阅槽、避免递归
- `references/18-module-boundaries.md`：模块边界四问、单一职责/高内聚低耦合/接口/隐藏实现/可替换检查
- `references/19-ui-kit.md`：LVGL 版本选择、v8/v9 组件库、只生成使用组件、双主题运行期切换、首批 5 个组件

### assets

- `assets/convention-sheet.md`：前置选择 + C 标准/Keil/switch 策略 + 目录 + 资源/构建/验证确认表
- `assets/err.h` / `assets/err.c`：统一 `err_t` 模板（生成到 `common/`，不 include HAL）
- `assets/bsp_uart_template.h`：BSP 多实例 UART ID 接口模板
- `assets/bsp_gpio_template.h`：BSP GPIO 资源 ID 接口模板
- `assets/bsp_i2c_template.h`、`bsp_spi_template.h`、`bsp_dma_template.h`：共用总线多实例接口模板
- `assets/bsp_adc_template.h`、`bsp_pwm_template.h`、`bsp_tim_template.h`、`bsp_exti_template.h`：BSP 外设接口模板
- `assets/bsp_pin_map_template.h`：BSP 引脚别名/资源 ID 映射模板
- `assets/app_template.h`、`assets/app_main_bare.c`、`assets/app_main_rtos.c`：app 接口与入口模板
- `assets/mw_fsm.h/.c`、`assets/mw_fsm_table.h/.c`：状态机框架/转移表模板
- `assets/drv_template.h/.c`：驱动句柄/ops/静态分配模板
- `assets/mw_static_pool.h/.c`：静态对象池模板
- `assets/ui_init_template.h/.c`：UI 入口 `ui_init/ui_deinit` 模板（生成到 `ui/generated/ui_init.c/h`）
- `assets/ui_events_template.h/.c`、`assets/ui_widgets_template.h/.c`：生成事件/共享控件入口模板
- `assets/ui_screen_template.h/.c`：生成屏幕接口模板（创建/销毁/更新）
- `assets/ui_custom_template.h/.c`：`ui/custom/ui_custom.c/h` 手写扩展模板
- `assets/ui_manifest_template.json`：`ui/generated/ui_manifest.json` 屏幕/对象/事件/资源清单模板
- `assets/codegen-plan.template.json`：`docs/codegen-plan.json` 模块→文件→引脚/库映射计划模板
- `assets/library-prune.template.json`：`docs/library-prune.json` 第三方库保留文件清单模板
- `assets/ui_kit/v8/`：LVGL 8.x 独立组件库（主题、按钮、卡片、状态栏、读数、弹窗、开关、滑块、进度、复选、圆弧、加载、文本、下拉、列表、状态灯、滚轮、数值输入、表格、折线图、键盘、导航栏、Toast、空状态、错误状态、徽标、横幅、提示、分段选择、步进；生成时只复制使用组件）
- `assets/ui_kit/v9/`：LVGL 9.x 独立组件库（同上；API/内部实现按 v9 独立；不与 v8 混用；生成时只复制使用组件）
- `assets/test_template.c`、`assets/fake_bsp.h/.c`、`assets/run_host_tests.ps1`/`.cmd`：host 测试与 Fake BSP 模板/运行脚本
- `assets/check_layers.ps1`/`.cmd`：分层/边界检查脚本
- `assets/CMakeLists.template.txt`、`assets/CMakePresets.template.json`：CMake 与 Debug/Release presets
- `assets/keil-setup-template.md`：无法确认 Keil/DFP 时的工程设置 README 模板
- `assets/third_party_manifest_template.txt`：`third_party/MANIFEST.sha256` 模板
- `assets/make_third_party_manifest.ps1`/`.cmd`：生成 third_party 哈希清单
- `assets/memory-budget-template.md`：Flash/RAM/栈/堆预算模板

### scripts
- `scripts/check_codegen.py`：校验 `docs/codegen-plan.json`；带 `--check-files` 时校验输入 sidecar、UI 组件子集、`ui_kit.h` 裁剪和 `ui_init` 文件
- `scripts/check_libraries.py`：按 `docs/library-prune.json` 逐文件核对第三方库目录，拒绝未声明的文件或缺失的保留文件

## 11. 生成后的回复格式

交付时向用户说明：

- 前置选择结果（裸机/RTOS + LTS、HAL/标准库、GUI + LVGL 版本、空项目/CubeMX、CMake/MDK）
- 生成的文件树
- 库版本/来源/License
- DEBUG/RELEASE 构建命令
- 已通过的检查（编译/0 警告/host 测试/代码审查）
- 未验证项（尤其是需要开发板和示波器确认的时序/电气问题）
- 需要用户确认或补齐的信息

## 12. 反模式

- 没问前置问题就生成代码，或只生成 DEBUG/RELEASE 之一。
- RTOS 不给 LTS 版本；HAL/标准库在同一工程混用；不确认 MCU 支持就瞎选。
- 空项目假装库已获取，或覆盖 CubeMX 已生成文件。
- 把 UI 代码放进 LVGL 源码目录，或把 LVGL 源码放进 `ui/`。
- `app` 调 HAL/寄存器；`drivers` 写 GPIO/引脚；`bsp` 写业务/设备语义；`common` 依赖上层；BSP 依赖 middleware。
- C 标准未确认就使用 C11 特性/C99 不兼容代码；未确认 Keil/DFP 就伪造 `.uvprojx`。
- 没有运行边界检查/主机测试，或把 Fake/测试桩编进固件；内存预算只写“够用”没有 map 依据。
- 每个 UART/I2C/SPI 复制一套 BSP，只支持单实例，DMA 只支持一个通道。
- BSP 公共头泄漏 `HAL_*`/`UART_HandleTypeDef`/寄存器；错误码混用 `bool`/`-1`。
- 驱动文件里写 `static` 可变实例状态、使用 `malloc`、回调不带 `p_ctx`。
- 复制粘贴业务状态机、入口/出口里立即切换、异步事件用单个变量。
- 只写“初始化/读取”注释；变量不写单位/所有权/并发；魔法数字。
- 忽略 `err_t`、返回未初始化对象、初始化失败泄漏资源、ISR 里阻塞/加锁。
- 为了 OOP 把单实例 LED/按键拆成多层函数指针；或者把所有东西塞进一个 God Module。
- 编译通过就宣称硬件验证通过；没有板级实测却写“已验证”。
