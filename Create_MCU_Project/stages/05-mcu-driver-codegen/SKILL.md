---
name: mcu-driver-codegen
description: 生成单片机工程的驱动/模块代码，并在写代码前先确认工程约定。当用户要新建工程或给已有工程添加驱动（传感器/外设/通信/显示）时使用：先按固定顺序问清构建方式（CMake/Keil）、运行方式（裸机/RTOS）、RTOS 类型（FreeRTOS 等）、是否用 GUI（LVGL 等）以及 UI 来源（用户提供设计稿 / AI 按业务功能生成），再给出《工程约定书》——推荐项目结构（Port 放板级 BSP：引脚/时钟/MSP/总线/片内 Flash/板载小件；Driver 放板外芯片驱动；Middleware 放自写通用组件；Common 放自写无硬件工具；ThirdParty 放外部库；App 只编排/服务）、注释类型、命名规范（snake_case + 作用域前缀，结构体用 struct xxx 不 typedef，变量带行注释）、内存预估、构建与集成方式——用户确认后才生成代码。硬性规则：delay 必须用 DWT/TIM/SysTick 硬件延时，禁止软件空循环；写代码前先估算 Flash/RAM，内存足够且有替换/多实例/测试/跨板需求时才用 C 面向对象（dev/ops + 调用方句柄，禁止 C++），裸机禁止动态内存；引脚只在 Port；App 可包含 Driver 公开头和 Port 板级头，app_main 不直接调 Port/Driver；Middleware/Common 不依赖 App/Driver/Port。生成时遵守架构约束：禁止新增 extern 全局、Driver 状态放调用方句柄、接口先行、ISR 共享数据说明、不用 malloc；模块边界四条自检（一句话职责/可移除/只看头文件/内部可改）；Port=BSP/Driver=板外芯片，Driver 不写 static 实例；事件总线/句柄按需；纯逻辑用 gcc + HAL 桩做 host 测试；生成后做 AI 自审并列出文件作用域变量及理由。支持自动检测底层库（HAL/StdPeriph/LL），与上游硬件搭建文档的引脚表、功能拆解的模块卡片严格对齐，产出可编译的 Driver/Port/App/UI 代码、CMake/Keil 集成文件、模块边界说明与自检报告。只生成代码与工程配置，不臆造硬件连接。
allowed-tools: 
disable: false
disable-model-invocation: false
---

# 单片机驱动代码生成（先定约定，再写代码）

## Overview

从"硬件搭建文档 + 功能拆解文档"出发，生成能直接编译进工程的驱动代码。核心顺序是**先约定、后代码**：

```
① 问清工程形态（构建/RTOS/GUI）
② 输出《工程约定书》：项目结构 + 命名 + 注释 + 构建集成 + 驱动模式 + 模块边界/启动表
③ 用户确认
④ 检测工程现状（库/目录/已有代码）
⑤ 对齐上游引脚表与模块卡片
⑥ 生成代码（驱动 → 应用 → UI；按需事件总线/工厂）
⑦ 集成构建 + host 测试 + 自检 + 交付说明
```

**本 skill 不做**：需求分析、选型、拆解、引脚分配（这些来自上游文档）；也不生成与引脚表矛盾的接线。

## 交付物

| 产出 | 时机 | 内容 |
| --- | --- | --- |
| 《工程约定书》 | 写代码前 | 项目结构树、命名规范、注释规范、内存预估、延时方案、构建方式、RTOS/GUI 集成方式、驱动模式、模块边界/启动表 |
| 内存预算 | 写代码前 | `Docs/memory-budget.md`：Flash/RAM/栈/堆/实例/缓冲 |
| 模块边界 | 写代码前/后 | `Docs/module-boundaries.md`：四条自检、启动顺序表、可裁剪说明 |
| 驱动代码 | 确认后 | 板外芯片：`Driver/<dev>/drv_<dev>.c/h`（句柄模式，状态由 App 持有）；板载小件：`Port/`；错误码/超时齐全 |
| Port 层 | 确认后 | `Port/port_pin_map.h`、`port_config.h`、`port_msp`、`port_board`、`port_gpio`、`port_delay`、`port_i2c`、`port_usart`、`port_flash`、板载 LED/按键/蜂鸣器 |
| Common/ThirdParty | 按需 | `Common/` 自写无硬件工具；`ThirdParty/` 外部库（许可证/版本/适配层） |
| 应用层 | 确认后 | `app_main.c` / `app_tasks.c`、App 服务（`app_tem_hum` 等）、`app_config.h`（仅业务参数） |
| UI 层 | 有 GUI 时 | `ui_<screen>.c/.h`、`ui_init()`、LVGL 移植对接 |
| 构建集成 | 确认后 | CMakeLists / Keil 分组与包含路径说明 |
| 自检报告 | 最后 | 编译、命名、注释、引脚一致性、混库、内存、硬件延时、无动态内存检查 |

## 核心原则

1. **先约定后代码**：没出《工程约定书》并经用户确认，不写驱动
2. **不猜底层库**：HAL / StdPeriph / LL 必须检测或询问，全程只用一套 API
3. **引脚以硬件搭建文档为准**：不擅自改脚、不凭空加模块
4. **Port = BSP，Driver = 板外芯片驱动**：`Port/` 放引脚、时钟、NVIC/MSP、总线、片内 Flash、板载 LED/按键/蜂鸣器；`Driver/` 放 TM1637、SHT30、W25Q64、ESP8266 等板外芯片驱动；`Driver/<dev>/drv_<dev>.c/h` 只调 Port 总线/GPIO，不碰 HAL/引脚
5. **命名按项目规范**：全小写 + 下划线，作用域/类型前缀；`_t` 只用于 typedef 类型名；**结构体用 `struct xxx`，不 typedef**
6. **状态封装**：禁止新增 extern 全局变量；Driver 状态放调用方句柄，Port 板载状态放 Port 实例；文件内 static 只用于明确单实例/常量
7. **接口先行**：先生成/确认 `.h`，再生成 `.c`；接口定下来，状态归属就被框住
8. **变量必注释**：每个全局/静态/局部变量、结构体成员都要行尾注释说明作用
9. **注释解释"为什么"**：参数、返回、时序、坑点，不写"这里读数据"这种废话
10. **错误码统一**：初始化/读写返回统一状态枚举，不用裸 `0/-1` 满天飞
11. **阻塞最小化**：RTOS 下驱动不长时间死等；裸机下用状态机/非阻塞
12. **不硬编码**：引脚、地址、频率、超时集中到 `config` 头或宏
13. **线程安全**：共享总线（I2C/SPI/UART）在 RTOS 下加互斥
14. **可编译**：include、defines、启动文件、链接脚本一步到位
15. **只生成代码**：硬件连接、器件选型、引脚分配不重做
16. **分层边界**：`app_main` 只调 App 服务；App 服务调 Driver（板外芯片）和 Port（板级初始化/时基/板载小件）；Driver 只调 Port 总线/GPIO/延时；Port 是唯一 include HAL 的用户层；Middleware 独立
17. **换器件只改两处**：换板只改 `Port/`（引脚/时钟/MSP/总线）；换板外芯片只改 `Driver/<dev>` 和对应 App 服务；Driver/App 不因换脚改动
18. **硬件延时**：`port_delay_us()` 必须基于 DWT/TIM/SysTick；禁止软件空循环/`__NOP` 校准
19. **先估内存再写**：写代码前出 `Docs/memory-budget.md`；RAM ≤70%、Flash ≤80%，不够先砍功能/换型号
20. **C 面向对象**：内存足够 **且** 有多实例/可替换/桩测试/跨板需求之一时用 `dev/ops` + 调用方句柄；单一实现/硬实时直接调用；单实例板载器件可直接放 Port；**只能用 C，禁止 C++**；裸机禁止 `malloc/free`
21. **引脚别名必须 PORT/PIN 分开**：`#define <名>_GPIO_PORT GPIOx` + `#define <名>_GPIO_PIN GPIO_PIN_n`（CubeMX 风格）；**禁止把端口/引脚打包成任何结构体（旧 `bsp_gpio_t` 也不行）**；Port GPIO 接口参数用 `(GPIO_TypeDef *p_port, uint16_t pin)`；Port 配置用 `xxx_port_ptr` + `xxx_pin`
22. **模块边界四条**：能否一句话说清职责？关掉 `.c` 能否链接（或只需桩）？只读 `.h` 是否会用？改内部实现是否不必改别人？两条答否就收紧接口
23. **Driver 默认句柄模式**：`Driver/<dev>/drv_<dev>.c/h` 的实例状态放调用方句柄；`.c` 里只允许 `static const` 常量/ops 表，**不要 `static struct` 实例状态**；多实例由 App/Port 持有
24. **事件总线/句柄按需**：只在跨模块、一对多、只通知事实时用事件总线；多实例用调用方句柄/静态数组；简单项目不硬套
25. **Host 测试纯逻辑**：状态机/协议/格式化/消抖用 `gcc + HAL 桩` 在 PC 上测，测试代码不进目标固件
26. **Common / ThirdParty 分层**：`Common/` 放自己写的无硬件工具（ring buffer、CRC）；`ThirdParty/` 放外部库（MultiButton、FreeRTOS、LVGL），不改上游、锁版本、保留 LICENSE、只让适配层 include
27. **边界自动检查**：`App/`、`Driver/`、`Middleware/`、`Common/` 搜索 `HAL_`、`GPIO_PIN_`、`GPIO_TypeDef`、`huart` 应为空；Port 是唯一 HAL 用户层，ThirdParty 只允许适配层引用

## 工作流程：驱动代码生成七步法

### 第 0 步：工程约定确认（必须先做，顺序固定）

**第一轮（2 题，一次问完）**：

| 顺序 | 问题 | 选项 |
| --- | --- | --- |
| 1 | 构建方式 | CMake（推荐）/ Keil MDK / 两者都要 |
| 2 | 运行方式 | 裸机（推荐课设）/ RTOS |

**第二轮（按上一轮结果）**：

| 条件 | 问题 | 选项 |
| --- | --- | --- |
| 选了 RTOS | 用哪个 RTOS | FreeRTOS（推荐）/ RT-Thread / Zephyr / 其他 |
| 总是问 | 是否需要 GUI | 不要 / 要 |

**第三轮（按上一轮结果）**：

| 条件 | 问题 | 选项 |
| --- | --- | --- |
| 选了要 GUI | 用哪个 GUI | LVGL（推荐）/ emWin / TouchGFX / 其他 |
| 选了要 GUI | **UI 来源** | 用户提供（设计稿/截图/已有代码）/ AI 按业务功能生成 / 其他 |
| 总是问 | 命名规范 | 按项目规范（snake_case + 前缀，结构体不用 typedef）（推荐）/ 自定义 |
| 总是问 | 底层库 | 自动检测 / 指定 HAL / 指定 StdPeriph / 指定 LL |

> 顺序固定：**构建 → 裸机/RTOS → RTOS 类型 → GUI → GUI 框架**，后一项依赖前一项，所以分三轮问，不要一次抛 7 个问题。
> 用户在一句话里已经说清（如"CMake + FreeRTOS + LVGL"）就跳过对应提问，只确认剩余项。
> 用 `ask_user_question` 选项式提问，别让用户填空。

**生成《工程约定书》**（模板 `assets/convention-sheet.md`），必须包含：

1. **项目结构树**：目录 + 文件 + 每个目录的职责（第 1 节）
2. **命名规范表**：文件/函数/变量/指针/结构体/枚举/宏/任务/UI/错误码（结构体用 `struct xxx`，不 typedef）
3. **注释规范**：文件头、函数、结构体、**变量行尾注释**、行内、分区
4. **构建方式**：CMake target 结构 或 Keil 分组、include 路径、宏定义
5. **RTOS/GUI 集成方式**：任务划分、优先级、栈；LVGL tick/flush/线程安全；**UI 来源（用户提供 / AI 生成）**
6. **代码分层**：`app_main（编排） / App 服务（业务） / Driver（板外芯片驱动 drv_*.c/h） / Port（BSP：引脚/时钟/MSP/总线/片内 Flash/板载小件） / Middleware（自写通用组件） / Common（自写工具） / ThirdParty（外部库）`
7. **配置归属**：引脚在 `Port/port_pin_map.h`，板级参数在 `Port/port_config.h`，业务参数在 `App/app_config.h`，板外芯片实例由 App 持有句柄
8. **架构约束**：无 extern 全局、状态放实例或文件内 static、接口访问、ISR 共享数据说明、不用 malloc（见 `references/architecture-constraints.md`）
9. **内存预估**：`Docs/memory-budget.md`，RAM ≤70%、Flash ≤80%（见 `references/memory-and-oop.md`）
10. **延时方案**：`port_delay_us()` 用 DWT/TIM/SysTick，禁止软件延时
11. **动态内存策略**：裸机禁止；RTOS 优先静态创建
12. **器件驱动模式**：Port = BSP 板级；Driver = 板外芯片驱动；Driver 实例由调用方句柄持有，`.c` 不写 static 实例；板载 LED/按键/蜂鸣器可直接留 Port
13. **模块边界**：四条自检 + 启动顺序表 + 可裁剪说明（见 `references/module-boundaries.md`）
14. **解耦手段**：事件总线（跨模块/一对多）、调用方句柄/ops（多实例/多类型）按需启用，简单项目不硬套
15. **Host 测试**：纯逻辑是否跑 `gcc + HAL 桩` 单测（见 `references/host-testing.md`）
16. **Common / ThirdParty**：自己写的无硬件工具放 `Common/`；外部库放 `ThirdParty/`，不改上游、锁版本、只让适配层 include

把约定书给用户看，问一句"按这个结构生成吗？"；用户改就改，**确认后才进入第 4 步**。

### 第 1 步：工程现状检测

| 检测项 | 方法 | 结论用途 |
| --- | --- | --- |
| 构建系统 | 有 `CMakeLists.txt` → CMake；有 `*.uvprojx`/`MDK-ARM/` → Keil；两者都有 → 询问以哪个为准 | 决定生成哪种构建配置 |
| CubeMX 工程 | 有 `.ioc` / `MX_*_Init()` → 按"方法1"处理（见下） | main 最小化，MX 收进 Port |
| 底层库 | `stm32f1xx_hal.h` / `Drivers/STM32F1xx_HAL_Driver` → HAL；`stm32f10x.h` + `stm32f10x_gpio.h` → StdPeriph；`stm32f1xx_ll_*.h` → LL | 决定 API 风格 |
| MCU 型号 | `stm32f1xx.h` 宏、`.ioc`、启动文件、链接脚本 | 决定 defines（`STM32F103xB`）与启动文件 |
| 目录约定 | 是否已有 `Port/`（BSP）、`Driver/`（板外芯片）、`App/`、`Common/`、`ThirdParty/`、`UI/`、`Middleware/`、`Core/` | 代码放哪、是否新建 |
| 已有驱动 | 同名 `Driver/<dev>/drv_<dev>.c` 是否存在；`Port/port_*.c` 是板级 | 覆盖/新增/改接口 |
| RTOS/GUI | `FreeRTOSConfig.h`、`ThirdParty/FreeRTOS`（或 Middleware 映射）、`lvgl/`、`lv_conf.h` | 已集成则复用，未集成则给移植步骤 |
| 编译能力 | 是否有 arm-none-eabi 工具链 / Keil 工程能打开 | 决定能否实际验证编译 |

**冲突处理**：用户说要 Keil 但只有 CMakeLists → 生成 Keil 工程说明并提示"需在 Keil 里新建工程并添加文件"；反之同理。

### 第 2 步：输入对齐（引脚与模块）

**必须读取**：
1. 硬件搭建文档的**引脚分配表**（模块 → 信号 → 引脚 → 复用 → 电平）
2. 功能拆解文档的**模块卡片**（模块编号、接口契约、验证方法）
3. 硬件选型清单（型号、接口、供电）

**对齐规则**：

| 情况 | 处理 |
| --- | --- |
| 引脚表与代码需求冲突（如 PWM 脚不是 TIM 通道） | 停下来告诉用户，回 `mcu-hardware-building` 修正，不擅自改 |
| 拆解文档有模块但引脚表没有 | 缺引脚，先补搭建文档 |
| 引脚表有但拆解文档没有 | 以引脚表为准生成，标注"未在拆解中登记" |
| 多个模块共用 I2C/SPI | 生成共享总线初始化（`port_i2c.c` 或 `port_soft_i2c.c`），各模块只用总线接口 |
| 上游文档缺失 | 只凭硬件清单生成时，要求用户提供引脚表；没有就停 |

**输出**：一份"模块 → 文件 → 引脚 → 依赖"的生成清单，给用户确认。

### 第 3 步：生成工程骨架与配置

按约定书生成：

- 目录：`App/ Middleware/ Driver/ Port/ Common/ ThirdParty/ UI/ Core/ Config/ Docs/ tests/host/`
- `Port/port_pin_map.h`：**所有引脚别名（`<名>_GPIO_PORT` / `<名>_GPIO_PIN`）**，只允许 Port 的 `.c` 使用；Driver/App 不引用引脚
- `Port/port_config.h`：总线实例、地址、时序、超时、时钟等板级配置
- `Port/port_delay.c/h`：硬件延时（DWT/TIM/SysTick），**禁止软件空循环**
- `Port/port_gpio.c/h`：GPIO 抽象（`GPIO_TypeDef *p_port, uint16_t pin` 参数）
- `Port/port_msp.c/h`：`HAL_*_MspInit`、时钟、NVIC、DMA 通道（板级差异）
- `Port/port_board.c/h`：板级初始化（CubeMX 方法1 可收 MX_*）
- `Port/port_i2c.c/h`、`port_spi.c/h`、`port_usart.c/h`：板级总线接口
- `Port/port_flash.c/h`：片内 Flash；板载 LED/按键/蜂鸣器也可直接放 Port
- `Driver/<dev>/drv_<dev>.c/h`：**板外芯片驱动**（TM1637/SHT30/W25Q64/ESP8266 等），句柄模式；只调 Port 总线/GPIO/延时
- `Middleware/`：自己写的通用组件（notify/soft_timer/shell）；不含外部库
- `Common/`：自己写的无硬件工具（ring buffer/CRC）
- `ThirdParty/`：外部库（MultiButton/FreeRTOS/LVGL）；不改上游，保留 LICENSE/版本，只让适配层 include
- `App/app_config.h`：**只放业务参数**（阈值、采样周期、默认模式），不放引脚
- `App/app_main.c`（裸机）或 `App/app_tasks.c`（RTOS）
- `Docs/memory-budget.md`：内存预估表（写代码前先填）
- `Docs/module-boundaries.md`：模块边界四条 + 启动顺序表 + 可裁剪说明
- `tests/host/`：纯逻辑 host 测试（HAL 桩 + fake + `test_*.c`）
- 构建文件：`CMakeLists.txt` 或 Keil 工程说明（见 `references/build-systems.md`）
- RTOS 第三方库放 `ThirdParty/FreeRTOS`（CubeMX 固定路径可映射）；GUI 第三方库放 `ThirdParty/lvgl`

### 第 4 步前：内存预估与 OOP 决策（写代码前必做）

1. 按 `references/memory-and-oop.md` 填 `Docs/memory-budget.md`：
   - Flash：代码 + 字库/图片 + 中间件
   - RAM：实例 + 全局/静态 + 缓冲 + 主栈 + 任务栈 + 堆 + LVGL 显存
   - 目标：RAM ≤70%（F103C8T6 约 14KB）、Flash ≤80%（约 51KB）
2. 内存足够 **且** 满足多实例/可替换实现/需桩测试/跨板复用之一 → 器件驱动用 **C 面向对象**（`dev/ops` + 调用方句柄），禁止 C++；单一实现/硬实时直接调用，不为 OOP 而 OOP
3. 内存紧张 → 降级为单实例/裁剪功能，仍用 C
4. 裸机 **禁止** `malloc/free`；RTOS 优先静态创建

### 第 4 步：生成驱动代码（Driver / Port 层）

**Port = BSP 板级层**；**Driver = 板外芯片驱动层**（见 `references/driver-port-split.md`）。

| 对象 | 放哪 | 文件 |
| --- | --- | --- |
| 引脚、时钟、MSP、NVIC、DMA | Port | `Port/port_pin_map.h`、`port_config.h`、`port_msp.c/h`、`port_board.c/h` |
| 总线 | Port | `Port/port_i2c.c/h`、`port_spi.c/h`、`port_usart.c/h` |
| 片内 Flash、板载 LED/按键/蜂鸣器 | Port | `Port/port_flash.c/h`、`port_key.c/h`、`port_led.c/h`、`port_buzzer.c/h` |
| 板外芯片（TM1637/SHT30/W25Q64/ESP8266） | Driver | `Driver/<dev>/drv_<dev>.c/h` |

**硬规则**：

- `Driver` 可以 include `port_i2c.h`/`port_spi.h`/`port_gpio.h`/`port_delay.h`，但**不 include HAL/`port_pin_map.h`**
- 只有 `Port` 的 `.c` include HAL；Driver 不出现 `GPIO_TypeDef`/`HAL_*`/`huart`
- Driver 实例状态放调用方句柄：`struct drv_<dev>`；`.c` 只允许 `static const` 常量/ops 表
- 多实例对象由 App/Port 持有；不要 `static struct drv_<dev> s_dev` 隐藏状态
- 单一实现直接调用；多类型/多实现才考虑 ops 表（`ops + void *ctx`）
- Driver 不写业务（显示什么、何时显示由 App 决定）；Port 不写芯片协议
- 板载 LED/按键/蜂鸣器可直接放 Port，不强行套 Driver

**先生成 `.h` 接口，确认后再生成 `.c`**（接口先行）。对每个板外器件：

1. 从 `references/module-catalog.md` 取协议、时序、必备函数
2. 默认按 `assets/driver_handle_template.c/h` 生成（句柄模式）；Port 板载单例可参考 `assets/port_template.c/h`
3. 套用命名与注释规范：snake_case + 前缀、**struct 不 typedef**、**每个变量行尾注释**
4. 统一错误码（`_t` 类型名）：

```c
typedef enum {
    PORT_OK = 0,          /* 成功 */
    PORT_ERR_PARAM,       /* 参数错误 */
    PORT_ERR_TIMEOUT,     /* 超时 */
    PORT_ERR_IO,          /* 总线/IO 错误 */
    PORT_ERR_NOT_READY,   /* 未初始化 */
    PORT_ERR_CRC          /* 校验失败 */
} port_status_t;
```

5. 引脚只从 `Port/port_pin_map.h` 取；Driver 不引用引脚，`app_main` 不出现引脚宏
6. 时序敏感模块（DHT11/DS18B20/超声波）必须用 `port_delay_us()`；**禁止软件空循环延时**
7. **状态封装**：禁止新增 `extern` 全局变量；Driver 状态放调用方句柄，Port 板载对象状态放 Port 实例
8. RTOS 下：
   - 共享总线加互斥（`port_i2c_lock/unlock`）
   - 驱动内不用 `vTaskDelay` 做器件时序；位时序用 `port_delay_us()` 硬件延时
   - 长操作给超时，不无限等
9. 裸机下：驱动不写死循环等待，返回超时错误
10. **模块边界**：按 `references/module-boundaries.md` 写 `Docs/module-boundaries.md`：四条自检、启动顺序表、可裁剪说明；驱动完成后逐条确认

### 第 5 步：生成应用层与 UI 层

**App 分层**：`app_main` 只做编排，**不直接调 Port/Driver**；每类器件由一个 App 服务封装：

| App 服务 | 文件 | 对外接口 | 内部调用 |
| --- | --- | --- | --- |
| 系统初始化 | `app_system.c/h` | `app_system_init` | `port_board_init`（Port） |
| 事件总线 | `app_event.c/h` | `app_event_init`、`app_event_publish`、`app_event_dispatch` | 无（纯软件，按需） |
| 温湿度 | `app_tem_hum.c/h` | `app_tem_hum_init`、`app_tem_hum_update`、`app_tem_get`、`app_humi_get` | `Driver/drv_dht11.h` |
| 光照 | `app_light.c/h` | `app_light_init`、`app_light_update`、`app_light_get` | `Driver/drv_bh1750.h` |
| 状态灯 | `app_status.c/h` | `app_status_init`、`app_status_set_fault` | `port_led`（板载，Port） |
| 时基 | `app_time.c/h` | `app_time_init`、`app_time_ms_get` | `port_tick`（Port） |
| 风扇 | `app_fan.c/h` | `app_fan_init`、`app_fan_duty_set` | `Driver/drv_fan.h`（板外/模块） |

**换器件只改两处**（如 DHT11→SHT30：改 `Driver/dht11` → `Driver/sht30` + `app_tem_hum.c`）；换板只改 `Port/`（引脚/时钟/总线），`app_main` 与业务模块不动。

**app_main 只做业务编排**：初始化顺序、周期调度、模块调用；不出现引脚宏、GPIO、Port/Driver 调用。

**启动顺序表**：`app_main_init()` 里的 init 串必须能列成有序表（板级 → 时基 → 服务 → 业务），写进 `Docs/module-boundaries.md`；顺序错会导致"偶发不工作"。

**事件总线（按需）**：只在跨模块、一对多、只通知事实时用（见 `references/event-bus.md`）；模块内部/需要返回值/强顺序直接调用。ISR 只用 `publish_from_isr`，队列深度/满策略/丢弃计数要明确。

**实例（按需）**：板外芯片句柄由 App 持有；单实例板载器件可直接 Port；多实例用静态数组/调用方对象，不 malloc；不为工厂而工厂。

**裸机**：`app_main.c` 里"初始化 + 超级循环 + 非阻塞调度"，不写 `HAL_Delay` 长阻塞。

**RTOS**：按约定书的任务表生成：

| 任务 | 优先级 | 栈 | 周期/触发 | 职责 |
| --- | --- | --- | --- | --- |
| `TaskSensor` | 中 | 256 word | 100ms | 采集并投递队列 |
| `TaskControl` | 高 | 256 word | 队列触发 | 控制逻辑 |
| `TaskComm` | 低 | 512 word | 事件 | 通信收发 |
| `TaskUI` | 低 | 512 word | 10ms | LVGL 刷新（如用） |

- 队列传结构体，不传裸指针到栈变量
- ISR 里用 `FromISR` API，**只做硬读写 + 投递**，不跑完整业务状态机
- 任务间共享数据用队列/互斥，不用全局裸变量
- **资源归属矩阵**：每个外设/共享缓冲写清"所有者任务 + 其它任务如何访问"（见 `references/rtos-guide.md`）；谁拥有，谁读写，其它任务只发请求

**GUI 来源（生成前必须确认）**：

| 来源 | 做法 |
| --- | --- |
| **用户提供** | 让用户给设计稿/截图/已有工程；按图还原，先列"屏幕 → 控件 → 数据来源 → 操作"映射；不臆造布局与文案 |
| **AI 按业务功能生成** | 先从功能拆解提炼界面清单（主页/设置/告警/调试），列出每屏用途与数据来源，让用户确认后再生成 |
| 其他 | 按用户说明处理 |

> AI 生成 UI 时，先确认"要几屏、每屏显示什么、能操作什么"，再写 `ui_<屏>.c`；不要直接堆控件。

**LVGL 实现要点**：

- `UI/ui_init.c`：`lv_init()` → 显示驱动注册 → 输入设备注册 → 首屏
- `UI/ui_<screen>.c/.h`：一屏一文件，`ui_<screen>_create()`
- tick：`lv_tick_inc(1)` 放 SysTick 或 1ms 定时器
- 刷新：`lv_timer_handler()` 在主循环或 UI 任务里周期性调用
- `flush_cb` 里用 DMA/SPI 异步刷屏，别在里面死等
- 多任务调用 LVGL 必须加互斥；LVGL 对象只在 UI 任务创建/销毁

### 第 6 步：集成构建

**CMake**：给根 `CMakeLists.txt` + 模块源文件列表 + include 路径 + defines；**每模块独立 `target_sources` 或 `add_library(<module> OBJECT ...)`**，便于裁剪；确认工具链文件与链接脚本。

**Keil**：分组（`Application`=Core/启动、`App`=业务、`Driver`=板外芯片、`Port`=BSP、`Common`、`ThirdParty`、`Middleware`、`Drivers`）、include 路径（含 `Driver`、`Port`、`Common`、`ThirdParty`）、宏定义（`USE_HAL_DRIVER`、`STM32F103xB`）、C99、MicroLIB；**每模块一个分组**，移除分组即可裁剪。

**可裁剪检查**：注释掉某模块 `.c`，只留桩，确认工程仍能链接；做不到就说明边界没切干净。

**验证**：

- CMake：`cmake -B build -G "Ninja"` → `cmake --build build`（工具链可用时）
- Keil：说明"添加文件 → 编译"，并列出易错项（缺启动文件、缺 defines、缺 include）

### 第 7 步：自检与交付

**Host 测试（如约定启用）**：

1. 按 `references/host-testing.md` 建 `tests/host/{hal_stub,fake}/`
2. 从 `assets/test_template.c` 复制测试，按模块改写断言
3. 运行 `assets/run_host_tests.ps1` 或 `gcc -std=c11 -Wall -Wextra -I... test_*.c ... -o ...`
4. 测试代码不加入 Keil/CMake 目标工程

**自检清单**：

```
□ 构建通过（或已说明无法编译的原因）
□ 无混库：同一文件不同时出现 HAL_/GPIO_SetBits
□ 引脚与硬件搭建文档逐条一致
□ 命名符合图1规范（snake_case + 前缀；无驼峰混用）
□ 结构体是 struct xxx，没有 typedef struct
□ 每个变量/结构体成员都有行尾注释
□ 无新增 extern 全局变量；Driver 状态在调用方句柄，Port 板载状态在 Port 实例
□ 函数返回统一错误码（port_status_t）
□ 无长阻塞（RTOS 任务里无 HAL_Delay 大延时）
□ 共享总线有互斥（RTOS）
□ 中断里只用 FromISR API；ISR 只做硬读写 + 投递，不跑完整业务状态机
□ RTOS 有资源归属矩阵：每个外设/共享缓冲的所有者任务明确
□ 模块边界四条自检通过；启动顺序表已写入 Docs/module-boundaries.md
□ 可裁剪：注释某模块 .c 后能链接，或已说明需要哪些桩
□ Port = BSP：Port 放引脚/时钟/MSP/总线/片内 Flash/板载小件
□ Driver = 板外芯片：`Driver/<dev>/drv_<dev>.c/h` 不出现 `GPIO_TypeDef`/引脚宏/`HAL_*`/`huart`
□ Driver `.c` 没有 `static struct` 实例状态（只允许 `static const` 常量/ops）
□ 多实例 Driver 对象由 App/Port 持有；换板只改 Port
□ 单一实现没有强套 ops；多类型/多实现才用 ops + ctx
□ 事件总线（如用）：事件契约/队列深度/满策略/ISR 投递/无事件环路
□ 实例（如用）：句柄由调用方持有，静态分配，不 malloc，换 Port 不改 App
□ Common 无 HAL/业务；ThirdParty 有 LICENSE/版本，只有适配层 include
□ Host 测试（纯逻辑）已通过，测试代码不进目标固件
□ 配置分层正确：引脚在 Port/port_pin_map.h，业务参数在 App/app_config.h
□ 引脚别名是 `<名>_GPIO_PORT` + `<名>_GPIO_PIN` 两个宏，没有 `bsp_gpio_t` 结构体
□ `port_gpio_*` 参数是 `(GPIO_TypeDef *p_port, uint16_t pin)`；Port 配置用 `xxx_port_ptr` + `xxx_pin`
□ app_main 只 include app_*.h，没有 port_*.h / <器件>.h / GPIO 调用
□ 其他 App 文件可 include Driver 公开头（如 app_tem_hum.c → drv_sht30.h）；板载小件可 include Port 公开头
□ 内存预算已填，.map 不超 RAM 70% / Flash 80%
□ port_delay_us 基于 DWT/TIM/SysTick，无软件空循环/__NOP 校准
□ 裸机无 malloc/free/calloc/realloc；RTOS 优先静态创建
□ 无 C++/class/模板；器件驱动为 C 结构体 + 函数指针
□ Driver 用句柄/对象；Port 用板载静态实例；多实例不复制代码
□ 边界扫描：`rg "HAL_|GPIO_PIN_|GPIO_TypeDef|huart" App Driver Middleware Common` 为空（Port/ThirdParty 适配层除外）
□ 生成的 .c 都已加入构建列表
□ 文件头注明库类型与生成日期
```

**AI 自审（换身份重读，见 `references/architecture-constraints.md`）**：

```
请检查生成代码中的所有全局变量和文件级 static 变量：
1. 变量名和类型；
2. 哪些函数读、哪些函数写；
3. 是否在中断或其他任务中被访问；
4. 是否存在竞争条件或原子性问题；
5. 作用域能否进一步收窄，或应归属哪个模块。
```

逐项判定：

| 检查 | 不合格信号 | 处理 |
| --- | --- | --- |
| 全局变量 | 出现 `extern` 或跨模块直接访问 | 改为 static 状态 + 访问函数 |
| 文件级 static | 无注释、未使用、只写一次 | 删除或收窄作用域 |
| 读写关系 | 多个函数随意写同一变量 | 明确唯一写入口 |
| 中断/任务访问 | 主循环与 ISR 同时读写、无保护 | 临界区/原子操作/队列 |
| 作用域 | 只在一个函数用却声明为文件级 | 移到函数内 static |

**文件作用域变量清单**（代码后必须附）：

| 变量 | 类型 | 大小 | 作用 | 为什么必须是文件级 |
| --- | --- | --- | --- | --- |
| `s_dht11_state` | `struct dht11_state` | 8B | 模块状态 | 跨函数保存初始化/计时状态 |

> 给不出理由的文件级变量，就是应该删掉的变量。

**交付说明**：文件清单、如何加入工程、初始化调用顺序、依赖的 Driver/Port 文件、内存预算、文件作用域变量清单、已知限制。

## 推荐项目结构

> 下面是**最大集合**；构建系统二选一：
> - **CMake**：只生成 `CMakeLists.txt` + `cmake/`，**没有 `MDK-ARM/`**
> - **Keil**：只生成 `MDK-ARM/<project>.uvprojx`，**没有 `CMakeLists.txt`/`cmake/`**

```
<project>/
├── CMakeLists.txt              # CMake 版；Keil 版没有
├── cmake/arm-none-eabi.cmake   # CMake 版；Keil 版没有
├── MDK-ARM/                    # Keil 版；CMake 版没有
│   └── <project>.uvprojx
├── App/                        # 业务（app_main 编排 + 服务）
│   ├── app_main.c              # 裸机入口 / RTOS 启动（只调 app_* 服务）
│   ├── app_tasks.c/h           # RTOS 任务（如用）
│   ├── app_common.h            # app_status_t
│   ├── app_system.c/h          # 系统初始化：app_system_init → port_board_init
│   ├── app_event.c/h           # 事件总线（如用：订阅/发布/分发）
│   ├── app_tem_hum.c/h         # 温湿度服务：持有 drv_dht11 句柄
│   ├── app_light.c/h           # 光照服务：持有 drv_bh1750 句柄
│   ├── app_status.c/h          # 状态指示服务：封装 port_led
│   ├── app_time.c/h            # 时基服务：封装 port_tick
│   ├── app_control.c/h         # 业务策略（只收业务数值）
│   └── app_config.h            # 业务参数（阈值/周期/默认模式），不放引脚
├── Middleware/                 # 自己写的通用组件（notify / soft_timer / shell）
├── Driver/                     # 板外芯片驱动（不碰 HAL/引脚）
│   ├── tm1637/drv_tm1637.c/h
│   ├── sht30/drv_sht30.c/h
│   ├── w25q64/drv_w25q64.c/h
│   ├── esp8266/drv_esp8266.c/h
│   └── fan/drv_fan.c/h
├── Port/                       # BSP 板级：引脚/时钟/MSP/总线/片内 Flash/板载小件
│   ├── port_pin_map.h          # 引脚别名（<名>_GPIO_PORT / <名>_GPIO_PIN）
│   ├── port_config.h           # 总线/地址/时序/超时/时钟配置
│   ├── port_board.c/h          # 板级初始化：统一调 MX_*（CubeMX 方法1）
│   ├── port_msp.c/h            # HAL_*_MspInit、时钟、NVIC、DMA
│   ├── port_common.h           # port_status_t 错误码
│   ├── port_gpio.c/h           # GPIO 抽象（port/pin 参数）
│   ├── port_delay.c/h          # 硬件延时（DWT/TIM/SysTick）
│   ├── port_usart.c/h          # 调试串口
│   ├── port_i2c.c/h            # 软件/硬件 I2C 总线
│   ├── port_spi.c/h
│   ├── port_flash.c/h          # 片内 Flash
│   ├── port_key.c/h            # 板载按键
│   ├── port_led.c/h            # 板载 LED
│   └── port_buzzer.c/h         # 板载蜂鸣器
├── Common/                     # 自写无硬件工具（ring buffer / CRC）
├── ThirdParty/                 # 外部库（MultiButton / FreeRTOS / LVGL），不改上游
├── Core/                       # 启动、系统、中断
│   ├── main.c
│   ├── stm32f1xx_it.c
│   └── system_stm32f1xx.c
├── Drivers/                    # CMSIS + HAL/StdPeriph（不动）
├── UI/                         # GUI 界面（如用 LVGL）
│   ├── ui_init.c/h
│   └── ui_home.c/h
├── Config/                     # 链接脚本、启动文件
├── tests/host/                 # 纯逻辑 host 测试（HAL 桩 + fake）
└── Docs/                       # 约定书、模块边界、内存预算、变更记录
```

### 参考工程：baremetal-layered

作者本机的 `D:\baremetal-layered`（STM32F103 + Keil + 裸机 + Shell）展示的是 **板级 LED/KEY/UART** 的 Port 实现：

- 该示例的 LED/KEY/UART 是板级小件，按本规则可直接留 `Port/`（示例采用旧 `Driver` 接口 + `Port` 实现的组织，可作参考）
- 板外芯片（TM1637/SHT30/W25Q64/ESP8266）按本规则放 `Driver/<dev>/drv_<dev>.c/h`，状态用调用方句柄
- `App` 只编排、`Middleware` 放自写通用组件、`main.c` 只做 HAL/Clock + `App_Init` + `while App_Run`

详见 `references/example-baremetal-layered.md`（含目录树、启动顺序、代码模式、与 skill 的命名差异）。

## 分层职责（与成熟 MCU 项目一致）

| 层 | 职责 | 允许 | 禁止 |
| --- | --- | --- | --- |
| **app_main（主流程）** | 初始化顺序、调度、模块编排 | 调 App 业务文件（`app_*`） | 直接调 Port/Driver、include `port_*.h`/`<器件>.h`、碰 GPIO/寄存器/引脚宏 |
| **App 业务/服务** | 封装器件、数据转换、控制策略、状态机 | 调 Driver/Port 函数、include 其公开头、用 Middleware | 直接操作 GPIO/寄存器、写引脚宏、把器件类型当对外接口 |
| **Driver** | 板外芯片驱动：TM1637/SHT30/W25Q64/ESP8266；句柄模式 | include Port 总线/GPIO/延时头；定义 `struct drv_<dev>`；只调 `port_*` | 写业务规则、include App/UI/Port 的板级实现、定义引脚宏、出现 `GPIO_TypeDef`/`HAL_*`/`huart` |
| **Port** | BSP 板级：引脚、时钟、MSP、NVIC、DMA、总线、片内 Flash、板载 LED/按键/蜂鸣器 | include `Drivers`/HAL、定义引脚宏、操作寄存器/外设 | 写芯片协议、写业务规则、include App/UI |
| **Middleware** | 自己写的通用组件：notify/soft_timer/shell | 独立编译，不依赖 HAL | 依赖 App/Driver/Port 的业务代码；混入外部库源码 |
| **Common** | 自己写的无硬件工具：ring buffer/CRC | 任何层可调用 | 依赖 HAL/业务；放外部库 |
| **ThirdParty** | 外部库：MultiButton/FreeRTOS/LVGL | 不改上游；保留 LICENSE/版本；只让适配层 include | 直接扩散 include 到业务；被随意修改 |
| **UI** | 界面创建与刷新（基于 LVGL） | 调 ThirdParty/Middleware 与 App 更新接口 | 直接读传感器/引脚、做业务计算 |
| **Core** | 启动、时钟、中断入口 | 初始化与中断分发 | 写业务逻辑 |

**依赖方向**：

```
app_main → App 业务 → Driver（板外芯片） → Port（BSP） → Drivers
App → Port（板载小件/初始化/时基）
App/Port → Middleware / Common
ThirdParty：由适配层（App/Port）接入；库本身零硬件依赖
Middleware / Common 不依赖 App/Driver/Port
Port 不依赖 Middleware（总线锁用空实现/弱钩子，由 App 在 RTOS 下注入互斥）
```

**解耦规则**：

- **app_main 不碰 Port/Driver**：只 include `app_*.h`，不 include `port_*.h`/`drv_*.h`、不调用芯片驱动
- **其他 App 业务文件可以包含 Driver/Port 公开头**：如 `app_tem_hum.c` include `drv_sht30.h`；但 `app_main` 绝对不行
- **Driver 句柄**：App/Port 持有 `struct drv_<dev>` 对象；Driver `.c` 不写 `static struct` 实例状态
- 温湿度这类能力封装在 `app_tem_hum.c`，对外提供 `app_tem_get()` / `app_humi_get()` / `app_tem_hum_update()`
- 换板：只改 `Port/`（引脚/时钟/MSP/总线），Driver/App 不动
- 换板外芯片：只改 `Driver/<dev>` 和对应 App 服务；`app_main` 与业务层不动
- 其他能力同理：光照 → `app_light`、状态灯 → `app_status`（板载 Port）、时基 → `app_time`（Port）、风扇 → `app_fan`
- 推荐业务层只依赖 App 接口（`app_tem_get`）而不是器件类型；需要直接包含时，只允许出现在 `app_main` 之外
- 跨模块一对多通知可用事件总线（`references/event-bus.md`）；模块内部/需要返回值直接调用

**引脚归属**：引脚宏只允许出现在 `Port/port_pin_map.h`，Driver/App 不引用。
`App/app_config.h` 只放业务参数（阈值、采样周期、默认模式）；**"引脚见 App/app_config.h" 是错误写法**。

**Port/Driver 归属**：`Port/` = BSP 板级（引脚/时钟/MSP/总线/片内 Flash/板载小件）；`Driver/<dev>/drv_<dev>.c/h` = 板外芯片驱动（句柄模式，只调 Port 总线/GPIO/延时）；Port 不写芯片协议，Driver 不写引脚。

详细版（含每个文件职责与依赖方向）见 `references/project-structure.md`。

## CubeMX 自动生成工程（方法1）

工程由 CubeMX 生成（有 `.ioc`、`MX_*_Init`）时，采用**方法1**：

1. **保留** `HAL_Init()` / `SystemClock_Config()` 在 `main.c`
2. **外设初始化收进 Port**：`MX_GPIO_Init` / `MX_USARTx_Init` / `MX_TIMx_Init` / `MX_ADC_Init` 由 `Port/port_board_init()` 统一调用
3. **main 最小化**：

```c
int main(void)
{
    HAL_Init();
    SystemClock_Config();
    app_main_init();      /* 内部 app_system_init() → port_board_init() */
    for (;;) {
        app_main_poll();
    }
}
```

4. **App 侧**：新增 `app_system.c/h`，`app_system_init()` 调 `port_board_init()`；`app_main_init()` 第一步调它
5. **CubeMX 选项**：Project Manager → Code Generator → 勾选 **Generate peripheral initialization as a pair of .c/.h files**，否则 `MX_*` 都塞在 `main.c`
6. **重新生成**：CubeMX 会重写 `main.c`，用 `git diff` 检查并重新应用"最小 main"补丁；Port/App 自定义文件不受影响
7. **中断**：`stm32f1xx_it.c` 保留生成的中断入口，ISR 只清标志/收发，不写业务

文件归属与完整步骤见 `references/cubemx-guide.md`。

## 命名规范（项目默认，按图1）

| 对象 | 规则 | 示例 |
| --- | --- | --- |
| 文件 | `Driver/<dev>/drv_<对象>.c/h`、`Port/port_*.c/h`（BSP）、`Common/common_*.c/h`、`app_<对象>.c` | `Driver/dht11/drv_dht11.c`、`Port/port_gpio.c`、`Common/common_crc.c`、`app_tem_hum.c` |
| 对外函数 | `<模块>_<对象>_<动作>`（对象在前，动作在后） | `bms_cell_voltage_get()`、`dht11_read()` |
| App 服务函数 | `app_<对象>_<动作>` | `app_tem_get()`、`app_humi_get()`、`app_status_set_fault()` |
| 初始化函数 | `<模块>_init()` | `dht11_init()`、`app_tem_hum_init()` |
| 静态函数 | `prv_<对象>_<动作>` | `prv_wait_ready()`、`prv_speed_get()` |
| 全局变量 | `g_` + 小写下划线 | `g_sys_tick_ms` |
| 全局指针 | `g_p_` + 描述 | `g_p_adc_buffer` |
| 静态变量 | `s_` + 小写下划线 | `s_adc_buf`、`s_dht11_state` |
| 静态指针 | `s_p_` + 描述 | `s_p_uart_handle` |
| 局部变量 | 小写下划线，无前缀，尽量简短 | `ret`、`len`、`timeout_ms` |
| 局部指针 | `p_` + 描述 | `p_data`、`p_ret` |
| 结构体 | `struct <模块>_<对象>`，**不 typedef** | `struct dht11_data` |
| 结构体成员 | 小写下划线 + 语义后缀 | `voltage_mv`、`timeout_ms`、`is_ready` |
| 成员指针 | 描述 + `_ptr` 后缀 | `rx_buf_ptr`、`next_node_ptr` |
| 枚举类型 | typedef 类型名 `_t` | `system_mode_t` |
| 枚举成员 | 全大写 + 下划线 | `SYSTEM_MODE_AUTO` |
| 宏 | 全大写 + 下划线 | `DHT11_DATA_PIN`、`BMS_MAX_VOLTAGE` |
| 错误码 | `port_status_t` + `PORT_*` | `PORT_OK`、`PORT_ERR_TIMEOUT` |
| 任务函数 | `vTask<名>` | `vTaskSensor` |
| 队列/信号量 | `g_<名>_queue` / `g_<名>_mutex` | `g_sensor_queue` |
| LVGL 对象 | `ui_<屏>_<控件>` | `ui_home_label_temp` |

**结构体不用 typedef**（按你的要求）：

```c
/* 定义 */
struct dht11_data {
    float temp_c;      /* 温度，单位℃ */
    float humi_pct;    /* 湿度，单位%RH */
    uint32_t tick_ms;  /* 采样时间戳，单位 ms */
};

/* 使用 */
struct dht11_data g_dht11_data;          /* 最近一次采样 */
struct dht11_data *p_data;               /* 采样数据指针 */
```

- 禁止 `typedef struct { ... } dht11_data_t;`
- 函数参数写 `struct dht11_data *p_out`
- 枚举仍按图1：`typedef enum { ... } system_mode_t;`

**通用规则**：布尔用 `is_`/`has_`；带单位后缀（`_ms`/`_us`/`_c`/`_pct`/`_mv`）；不用拼音缩写；循环变量可用 `i/j`；`_t` 只用于类型名，绝不做变量名。

## 注释规范（默认）

**文件头（Doxygen）**：

```c
/**
 * @file    dht11.c
 * @brief   DHT11 温湿度传感器驱动（Driver 层）
 * @author  <团队/作者>
 * @date    2026-03-01
 * @version 1.0.0
 * @note    基于 STM32F103 HAL 库；通过 port_gpio/port_delay_us 访问硬件
 */
```

**函数（Doxygen）**：

```c
/**
 * @brief  读取一次温湿度
 * @param  p_out 输出数据（温度/湿度/时间戳）
 * @retval PORT_OK 成功；PORT_ERR_TIMEOUT 无响应；PORT_ERR_CRC 校验失败
 * @note   两次读取间隔需 ≥1s；内部使用 port_delay_us 实现时序
 */
port_status_t dht11_read(struct dht11_dev *p_self, struct dht11_data *p_out);
```

**结构体/枚举**：`@brief` 说明用途，成员用行尾注释；结构体用 `struct xxx`，不 typedef。

**变量行注释（强制）**：每个全局/静态/局部变量、结构体成员都要写行尾注释说明作用。

```c
struct dht11_state {                 /* DHT11 实例状态（定义在 dht11.h） */
    uint8_t is_ready;                /* 1=初始化完成 */
    uint32_t last_read_ms;           /* 上次读取时刻，限制 1s 间隔 */
};

static struct dht11_dev s_dht11;     /* DHT11 实例（App 层创建） */

uint8_t ret;                         /* 函数返回值 */
```

**行内**：`/* 等待 DHT11 拉低响应，约 80us */` 或 `//`，只解释"为什么"。

**分区**：`/* ==================== 私有函数 ==================== */`。

**中文 vs 英文**：默认中文注释、英文标识符；团队要求英文时整套切换，不混用。

详细对照与"好/坏注释"例子见 `references/naming-and-comments.md`。

## 库适配（检测后全程一致）

| 能力 | HAL | StdPeriph |
| --- | --- | --- |
| GPIO 置位 | `HAL_GPIO_WritePin` | `GPIO_SetBits` |
| 时钟 | `__HAL_RCC_GPIOA_CLK_ENABLE()` | `RCC_APB2PeriphClockCmd` |
| 毫秒延时 | `HAL_Delay` | `DelayMs`（Port） |
| 微秒延时 | 定时器/`DelayUs`（Port） | `DelayUs`（Port） |
| 串口发送 | `HAL_UART_Transmit` | `USART_SendData` + 等 TXE |
| 串口接收中断 | `HAL_UART_Receive_IT` + 回调 | `USART_ITConfig` + `USARTx_IRQHandler` |
| PWM | `HAL_TIM_PWM_Start` + `__HAL_TIM_SET_COMPARE` | `TIM_Cmd` + `TIM_SetCompareX` |
| ADC | `HAL_ADC_Start` + `HAL_ADC_GetValue` | `ADC_SoftwareStartConvCmd` + `ADC_GetConversionValue` |

> 同一文件禁止混用；`USE_HAL_DRIVER` 可用于条件编译，但默认不生成双库兼容代码。
> LL 库按 HAL 分支处理，函数用 `LL_` 前缀。

## RTOS 集成要点（FreeRTOS）

- **任务划分**：传感/控制/通信/UI 各一任务，职责单一
- **优先级**：控制 > 传感 > 通信 > UI；UI 最低
- **栈**：按函数调用深度估，默认 256～512 word，LVGL 任务 1KB+
- **通信**：队列传值、信号量同步、互斥保护总线与共享状态
- **ISR**：只做硬读写 + 投递，用 `FromISR` 版本；不跑完整业务状态机
- **资源归属**：每个外设/共享缓冲有所有者任务；其它任务只发请求，不直接读写
- **时间架构**：任务延时 / 队列超时 / 软件定时器 / 硬件定时器选型统一，不混用多套写法
- **延时**：任务里用 `vTaskDelay`/`osDelay`；器件时序必须用 `port_delay_us()`（DWT/TIM/SysTick），禁止软件空循环
- **堆**：优先静态创建（`xTaskCreateStatic`、静态队列）；必须用堆时 `configTOTAL_HEAP_SIZE` 至少 8KB（含 LVGL 时 16KB+），并写入内存预算
- **看门狗**：任务喂狗或空闲钩子，别在中断喂

其他 OS（RT-Thread/Zephyr）只替换 API 层，任务/队列/互斥模型同理，详见 `references/rtos-guide.md`。

## GUI 集成要点（LVGL）

- `lv_init()` → 注册显示（buffer + flush_cb）→ 注册输入（read_cb）→ 建首屏
- tick：1ms 调 `lv_tick_inc(1)`
- 刷新：主循环/UI 任务周期调 `lv_timer_handler()`
- `flush_cb` 用 DMA/SPI 异步，回调里 `lv_disp_flush_ready()`
- 显存：单缓冲 ≥ 屏 1/10，双缓冲更流畅；RAM 紧就小缓冲 + 局部刷新
- 线程安全：LVGL 只在 UI 任务操作，其他任务发消息
- 文件：一屏一文件，`ui_<screen>_create()`

emWin/TouchGFX 为商业库，生成时只给对接桩与目录约定，不复制其源码。

## 构建集成要点

- **CMake**：`arm-none-eabi` 工具链文件、`-mcpu=cortex-m3 -mthumb`、链接脚本、`-Wl,--gc-sections`、`-specs=nano.specs`；源文件显式列出或按目录收集；**每模块独立 `target_sources`/OBJECT 库**；defines 含 `USE_HAL_DRIVER`、`STM32F103xB`
- **Keil**：分组与目录一致；**每模块一个分组**便于裁剪；include 路径含 `Core/Inc`、`Drivers/...`、`Port`、`Driver`、`Common`、`ThirdParty`、`App`、`UI`、`Middleware`；C99；MicroLIB；启动文件选对型号
- 生成后把"需要手动做的事"列清楚（Keil 新建工程、添加文件、选启动文件）
- 生成后做一次"移除模块 `.c` + 桩"的链接检查

## Resources

### references/
- `project-structure.md`：项目结构详解（CMake/Keil × 裸机/RTOS × GUI），目录职责与依赖方向
- `cubemx-guide.md`：CubeMX 方法1（保留 HAL_Init/SystemClock，MX_* 收进 port_board，main 最小化，重新生成流程）
- `naming-and-comments.md`：命名规范（图1：snake_case + 前缀、struct 不 typedef、指针前缀）、注释模板、变量行注释、好/坏例子
- `architecture-constraints.md`：生成前架构约束（无 extern 全局/static 状态/接口先行/ISR 共享说明/不用 malloc）、AI 自审清单、文件作用域变量说明
- `module-boundaries.md`：模块边界四条、高内聚/低耦合/单向依赖、启动顺序表、可裁剪检查、反模式
- `driver-port-split.md`：**Port=BSP / Driver=板外芯片**、板载 vs 板外、句柄模式、ops 选择表、旧模式兼容、迁移
- `common.md`：Common 自写工具规则（ring buffer/CRC），无硬件依赖
- `third-party.md`：ThirdParty 外部库规则（license/版本/include 收敛/硬件注入/tick 上下文）
- `event-bus.md`：事件契约、同步/异步、ISR 投递、队列/背压、事件环路、自检
- `host-testing.md`：host 测试目录、HAL 桩、fake、gcc 编译、测什么/不测什么
- `build-systems.md`：CMakeLists 模板、工具链、链接脚本、Keil 分组/包含/宏/启动文件
- `rtos-guide.md`：FreeRTOS 任务/队列/互斥/ISR/堆、资源归属矩阵、时间架构，RT-Thread 与 Zephyr 差异
- `gui-guide.md`：LVGL 移植清单、tick/flush/输入/线程安全、屏幕文件模板
- `driver-patterns.md`：旧 Driver 接口 + Port 实现模型（兼容参考）；新项目看 driver-port-split.md + driver_handle_template
- `memory-and-oop.md`：内存预估（Flash/RAM/栈/堆/实例）、C 面向对象写法、动态内存规则
- `module-catalog.md`：常见模块（OLED/DHT11/超声波/MPU6050/ESP8266/舵机/继电器/按键/ADC）协议、时序、必备函数、坑点
- `example-baremetal-layered.md`：真实参考工程（App/Middleware/Driver/Port、Notify、SoftTimer、启动顺序、命名差异）
- `case-study-fan.md`：温控风扇两套生成示例（旧接口/Port 模型，仅历史参考；新项目看 Port=BSP/Driver=板外芯片）

### assets/
- `convention-sheet.md`：《工程约定书》模板（结构/命名/注释/构建/集成/驱动模式/启动表/host 测试）
- `combined_driver_template.h` / `combined_driver_template.c`：旧合并模式骨架（仅兼容）
- `drv_template.h` / `port_template.c` / `port_template.h`：旧接口/Port 模型参考；`port_template` 可作板载单例
- `driver_handle_template.c/h`：**板外芯片驱动句柄模板（默认）**，状态由调用方持有
- `check_layers.ps1`：分层边界扫描（App/Driver/Middleware/Common 不得出现 HAL/引脚/句柄）
- `test_template.c` / `run_host_tests.ps1`：host 测试模板与一键脚本
- `port_delay_dwt.c` / `port_delay_dwt.h`：硬件延时模板（DWT CYCCNT + HAL_Delay）
- `app_main_bare.c` / `app_main_rtos.c`：裸机与 RTOS 入口模板
- `ui_screen_template.c` / `ui_screen_template.h`：LVGL 屏幕模板
- `CMakeLists.template.txt`：CMake 根模板

## 注意事项

- **必须先问构建/RTOS/GUI**：顺序固定（构建 → 裸机/RTOS → RTOS 类型 → GUI → GUI 框架），别跳
- **约定书未确认不写代码**：结构、命名、注释先定，避免返工
- **接口先行**：先生成 `.h` 并确认，再写 `.c`
- **App 只 include Driver/Port 需要的头**：`app_tem_hum.c` 可 include `drv_sht30.h`；板载小件/初始化可 include Port 公开头；`app_main.c` 只能 include `app_*.h`
- **UI 来源先确认**：用户提供设计稿就按图还原；AI 生成先出界面清单让用户确认
- **CubeMX 工程按方法1**：main 只留 HAL_Init/SystemClock/app_main；`MX_*` 收进 `port_board_init()`；重新生成后重放 main 补丁
- **结构体不 typedef**：统一 `struct xxx`，函数参数写 `struct xxx *p_out`
- **模块边界四条**：一句话职责、可移除、只看头文件、内部可改；两条答否就收紧接口
- **Port = BSP**：Port 放板级（引脚/时钟/MSP/总线/片内 Flash/板载小件）；Driver 放板外芯片
- **Driver 句柄**：Driver `.c` 禁止 `static struct` 实例状态；实例放 App/Port 句柄
- **Driver 头不碰硬件**：`drv_<dev>.h`/`.c` 禁止 `GPIO_TypeDef`/引脚宏/`HAL_*`/`huart`；Port 才碰
- **事件/实例按需**：跨模块一对多用事件总线；多实例用调用方句柄/静态数组；简单项目直接调用
- **RTOS 资源有主人**：一个外设一个所有者任务；ISR 只硬读写 + 投递
- **纯逻辑要 host 测**：状态机/协议/格式化/消抖用 gcc + HAL 桩，测试代码不进固件
- **变量必须行注释**：全局/静态/局部/成员都要说明作用
- **禁止 extern 全局**：状态放调用方句柄或 Port 实例，通过函数访问
- **写代码前先估内存**：出 `Docs/memory-budget.md`；RAM ≤70%、Flash ≤80%，不够先砍功能/换型号
- **C 面向对象**：内存足够 **且** 满足多实例/可替换实现/需桩测试/跨板复用之一时用 `dev/ops` + 句柄；单实现/硬实时直接调用；**只能用 C，禁止 C++**
- **Common/ThirdParty**：自写工具放 Common；外部库放 ThirdParty，不改上游、锁版本、只让适配层 include
- **裸机禁止动态内存**：不用 `malloc/free`；RTOS 优先静态创建
- **延时必须硬件**：`port_delay_us()` 基于 DWT/TIM/SysTick；禁止软件空循环/`__NOP` 校准
- **引脚不自行发挥**：与硬件搭建文档逐条对齐；不一致就停
- **库类型不猜**：检测不到就问；混库是编译失败的头号原因
- **时序敏感模块先解决硬件 us 延时**：DHT11/DS18B20/超声波没有硬件 us 延时就是废代码
- **RTOS 下不阻塞**：驱动不长时间死等；ISR 不做重活
- **GUI 不跨任务操作**：LVGL 对象只在 UI 任务创建/销毁
- **不复制商业库源码**：emWin/TouchGFX 只给对接说明
- **生成后必须自检**：至少检查 include、defines、启动文件、源文件是否加入构建
- **文档与代码一致**：文件头写清库类型、日期、引脚来源

## 反模式

- 没问构建方式就生成 CMake 或 Keil 工程
- 直接写代码，不给项目结构与命名约定
- 同一文件混用 HAL 与 StdPeriph
- 引脚与硬件搭建文档不一致，或擅自改脚
- 驱动里写死 `HAL_Delay(1000)`（RTOS 任务直接卡死）
- 中断里调用 `HAL_Delay` 或阻塞 API
- 所有变量叫 `temp1`、`data2`，所有函数叫 `init()`、`read()`
- 注释只写"初始化"三个字
- 用 `typedef struct { ... } xxx_t;` 给结构体取别名（要求直接用 `struct xxx`）
- 新增 `extern` 全局变量让别的模块直接访问
- App 层直接操作 GPIO，或把引脚宏散落到业务逻辑（实例配置通过 `_GPIO_PORT` / `_GPIO_PIN` 传参除外）
- 把引脚打包成 `bsp_gpio_t` 结构体，或 Port GPIO 接口用结构体传参（应用 `(port, pin)`）
- 引脚别名只写一个 `{ GPIOx, GPIO_PIN_n }` 复合宏（应拆成 `_GPIO_PORT` + `_GPIO_PIN`）
- `app_main` 直接 include `port_*.h`/`<器件>.h` 或调用 `dht11_*`/`port_*`（应先经 App 业务文件）
- 把引脚定义放进 `App/app_config.h`（应在 `Port/port_pin_map.h`）
- 把器件驱动（DHT11/BH1750/OLED 等板外芯片）放进 Port（应在 `Driver/<dev>/`）
- 把板载 LED/按键/蜂鸣器硬塞进 Driver（板载小件留 Port/BSP 即可）
- Driver `.c` 里写 `static struct drv_<dev>` 实例状态（应放调用方句柄）
- 外部库放 Middleware/Common 或被直接修改（应放 ThirdParty，锁版本、保留 LICENSE）
- Common 里出现 HAL/业务代码（只放无硬件工具）
- Driver 里写业务规则、定义引脚宏或 include App/UI
- App 直接 include ThirdParty 库头（应由适配层收敛）
- Middleware 里写业务代码或直接依赖 App/Driver/Port
- 用软件空循环/`__NOP` 校准做延时（必须 DWT/TIM/SysTick）
- 写代码前不估 Flash/RAM，直接堆功能
- 裸机使用 `malloc/free`，或 RTOS 无节制用堆
- 用 C++ 写驱动（只能用 C）
- 每个器件只做单例、多实例就复制一遍代码（应用 dev/cfg/state）
- God Module：`bsp.c`/`main.c` 几千行，初始化、通信、UI、存储全在一起
- 循环 include：`A.h` 包含 `B.h`，`B.h` 又包含 `A.h`
- 配置散落：采样周期在 `dht11.c`、`freertos.c`、`modbus` 各写一份
- ISR 里解析协议、刷 UI、跑完整业务状态机
- 板外芯片驱动里出现 `GPIO_TypeDef`、引脚宏或 `HAL_*`（应只在 Port/BSP）；板载小件硬塞进 Driver
- 简单项目硬加事件总线/工厂，或为了"设计模式"把简单函数拆成策略族
- 事件总线没有事件契约/队列深度/满策略，或形成 A→B→A 事件风暴
- 只拆文件不拆依赖：文件变多，全局变量和互相 include 更多
- 纯逻辑没有 host 测试，或测试代码被编进目标固件
- 变量/结构体成员没有行尾注释
- 只给 `.c` 不给 `.h`，或接口没确认就写实现
- 文件作用域静态变量给不出存在理由，也不列清单
- 函数命名动作在前（`get_cell_voltage`），不是"模块_对象_动作"
- LVGL 在多个任务里同时操作对象
- 生成 `.c` 但没加进 CMake/Keil 源文件列表
