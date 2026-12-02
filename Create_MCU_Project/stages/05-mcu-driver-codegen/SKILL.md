---
name: mcu-driver-codegen
description: 生成单片机工程的驱动/模块代码，并在写代码前先确认工程约定。当用户要新建工程或给已有工程添加驱动（传感器/外设/通信/显示）时使用：先按固定顺序问清构建方式（CMake/Keil）、运行方式（裸机/RTOS）、RTOS 类型（FreeRTOS 等）、是否用 GUI（LVGL 等）以及 UI 来源（用户提供设计稿 / AI 按业务功能生成），再给出《工程约定书》——推荐项目结构（器件驱动并入 BSP，app_main 只编排、其他 App 文件封装 BSP、Middleware 独立）、注释类型、命名规范（snake_case + 作用域前缀，结构体用 struct xxx 不 typedef，变量带行注释）、构建与集成方式——用户确认后才生成代码。分层上：app_main 不直接调 BSP；app_tem_hum/app_control 等其他 App 文件可以包含 BSP 公开头并封装（如 bsp_dht11.h → app_tem_get），换传感器只改对应 App 文件；引脚与硬件交互全部放 BSP；Middleware 不依赖 App/BSP。生成时遵守架构约束：禁止新增 extern 全局、模块状态放文件内 static 结构体、接口先行、ISR 共享数据说明、不用 malloc；生成后做 AI 自审并列出文件作用域变量及理由。支持自动检测底层库（HAL/StdPeriph/LL），与上游硬件搭建文档的引脚表、功能拆解的模块卡片严格对齐，产出可编译的 bsp_*.c/h、App 业务层、UI 层（如用 LVGL）、CMake/Keil 集成文件与自检报告。只生成代码与工程配置，不臆造硬件连接。
allowed-tools: 
disable: false
disable-model-invocation: false
---

# 单片机驱动代码生成（先定约定，再写代码）

## Overview

从"硬件搭建文档 + 功能拆解文档"出发，生成能直接编译进工程的驱动代码。核心顺序是**先约定、后代码**：

```
① 问清工程形态（构建/RTOS/GUI）
② 输出《工程约定书》：项目结构 + 命名 + 注释 + 构建集成
③ 用户确认
④ 检测工程现状（库/目录/已有代码）
⑤ 对齐上游引脚表与模块卡片
⑥ 生成代码（驱动 → 应用 → UI）
⑦ 集成构建 + 自检 + 交付说明
```

**本 skill 不做**：需求分析、选型、拆解、引脚分配（这些来自上游文档）；也不生成与引脚表矛盾的接线。

## 交付物

| 产出 | 时机 | 内容 |
| --- | --- | --- |
| 《工程约定书》 | 写代码前 | 项目结构树、命名规范、注释规范、构建方式、RTOS/GUI 集成方式 |
| 驱动代码 | 确认后 | `bsp_<module>.c/.h`，含初始化/读写/错误码/超时 |
| 应用层 | 确认后 | `app_main.c` / `app_tasks.c`、App 服务（`app_tem_hum` 等）、`app_config.h`（仅业务参数） |
| UI 层 | 有 GUI 时 | `ui_<screen>.c/.h`、`ui_init()`、LVGL 移植对接 |
| 构建集成 | 确认后 | CMakeLists / Keil 分组与包含路径说明 |
| 自检报告 | 最后 | 编译、命名、注释、引脚一致性、混库、阻塞检查 |

## 核心原则

1. **先约定后代码**：没出《工程约定书》并经用户确认，不写驱动
2. **不猜底层库**：HAL / StdPeriph / LL 必须检测或询问，全程只用一套 API
3. **引脚以硬件搭建文档为准**：不擅自改脚、不凭空加模块
4. **一模块一文件**：`bsp_<module>.c/h`，接口最小、职责单一
5. **命名按项目规范**：全小写 + 下划线，作用域/类型前缀；`_t` 只用于 typedef 类型名；**结构体用 `struct xxx`，不 typedef**
6. **状态封装**：禁止新增 extern 全局变量；模块状态放文件内 `static` 结构体，外部只能通过函数访问
7. **接口先行**：先生成/确认 `.h`，再生成 `.c`；接口定下来，状态归属就被框住
8. **变量必注释**：每个全局/静态/局部变量、结构体成员都要行尾注释说明作用
9. **注释解释"为什么"**：参数、返回、时序、坑点，不写"这里读数据"这种废话
10. **错误码统一**：初始化/读写返回统一状态枚举，不用裸 `0/-1` 满天飞
11. **阻塞最小化**：RTOS 下驱动不长时间死等；裸机下用状态机/非阻塞
12. **不硬编码**：引脚、地址、频率、超时集中到 `config` 头或宏
13. **线程安全**：共享总线（I2C/SPI/UART）在 RTOS 下加互斥
14. **可编译**：include、defines、启动文件、链接脚本一步到位
15. **只生成代码**：硬件连接、器件选型、引脚分配不重做
16. **分层边界**：`app_main` 只调 App 服务；App 服务封装 BSP；BSP 负责硬件与引脚；Middleware 独立
17. **换芯片只改一处**：传感器/执行器更换只改对应 App 服务的 BSP 调用，业务层不动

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
6. **代码分层**：`app_main（编排） / App 服务（适配 BSP） / BSP（硬件交互/引脚/器件驱动） / UI（界面） / Middleware（独立）`
7. **配置归属**：引脚在 `BSP/bsp_pin_map.h`，板级参数在 `BSP/bsp_config.h`，业务参数在 `App/app_config.h`
8. **架构约束**：无 extern 全局、状态放文件内 static 结构体、接口访问、ISR 共享数据说明、不用 malloc（见 `references/architecture-constraints.md`）

把约定书给用户看，问一句"按这个结构生成吗？"；用户改就改，**确认后才进入第 4 步**。

### 第 1 步：工程现状检测

| 检测项 | 方法 | 结论用途 |
| --- | --- | --- |
| 构建系统 | 有 `CMakeLists.txt` → CMake；有 `*.uvprojx`/`MDK-ARM/` → Keil；两者都有 → 询问以哪个为准 | 决定生成哪种构建配置 |
| CubeMX 工程 | 有 `.ioc` / `MX_*_Init()` → 按"方法1"处理（见下） | main 最小化，MX 收进 BSP |
| 底层库 | `stm32f1xx_hal.h` / `Drivers/STM32F1xx_HAL_Driver` → HAL；`stm32f10x.h` + `stm32f10x_gpio.h` → StdPeriph；`stm32f1xx_ll_*.h` → LL | 决定 API 风格 |
| MCU 型号 | `stm32f1xx.h` 宏、`.ioc`、启动文件、链接脚本 | 决定 defines（`STM32F103xB`）与启动文件 |
| 目录约定 | 是否已有 `BSP/`（含器件驱动）、`App/`、`UI/`、`Core/` | 代码放哪、是否新建 |
| 已有驱动 | 同名 `bsp_<module>.c` 是否存在 | 覆盖/新增/改接口 |
| RTOS/GUI | `FreeRTOSConfig.h`、`Middlewares/Third_Party/FreeRTOS`、`lvgl/`、`lv_conf.h` | 已集成则复用，未集成则给移植步骤 |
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
| 多个模块共用 I2C/SPI | 生成共享总线初始化（`bsp_i2c.c` 或 `bsp_soft_i2c.c`），各模块只用总线接口 |
| 上游文档缺失 | 只凭硬件清单生成时，要求用户提供引脚表；没有就停 |

**输出**：一份"模块 → 文件 → 引脚 → 依赖"的生成清单，给用户确认。

### 第 3 步：生成工程骨架与配置

按约定书生成：

- 目录：`BSP/ App/ UI/ Core/ Middlewares/ Config/`
- `BSP/bsp_pin_map.h`：**所有引脚宏**（端口/引脚号），只允许 BSP 层使用
- `BSP/bsp_config.h`：总线实例、地址、时序、超时、时钟等板级配置
- `App/app_config.h`：**只放业务参数**（阈值、采样周期、默认模式），不放引脚
- `App/app_main.c`（裸机）或 `App/app_tasks.c`（RTOS）
- 构建文件：`CMakeLists.txt` 或 Keil 工程说明（见 `references/build-systems.md`）
- RTOS 已集成：`FreeRTOSConfig.h` 只给"需要确认的参数"（堆、tick、优先级），不整份重写
- GUI 已集成：`lv_conf.h` 只给关键项（色深、显存、字体、tick），不整份重写

### 第 4 步：生成驱动代码

驱动文件统一输出到 `BSP/`（与 `bsp_delay`/`bsp_i2c` 同目录），**不再单独建 `Module/`**。

**先生成 `.h` 接口，确认后再生成 `.c`**（接口先行，见 `references/architecture-constraints.md`）。对每个模块：

1. 从 `references/module-catalog.md` 取协议、时序、必备函数
2. 按 `assets/driver_template.h/.c` 的骨架生成
3. 套用命名与注释规范：snake_case + 前缀、**struct 不 typedef**、**每个变量行尾注释**
4. 统一错误码（`_t` 类型名）：

```c
typedef enum {
    BSP_OK = 0,          /* 成功 */
    BSP_ERR_PARAM,       /* 参数错误 */
    BSP_ERR_TIMEOUT,     /* 超时 */
    BSP_ERR_IO,          /* 总线/IO 错误 */
    BSP_ERR_NOT_READY,   /* 未初始化 */
    BSP_ERR_CRC          /* 校验失败 */
} bsp_status_t;
```

5. 引脚从 `BSP/bsp_pin_map.h` 宏取，不写死在函数里；App 层不出现任何引脚宏
6. 时序敏感模块（DHT11/DS18B20/超声波）必须在文档里写清 us 延时来源
7. **状态封装**：禁止新增 `extern` 全局变量；模块状态放文件内 `static` 结构体（`struct <模块>_state`），外部只能通过函数访问
8. RTOS 下：
   - 共享总线加互斥（`bsp_i2c_lock/unlock`）
   - 驱动内不用 `vTaskDelay` 做器件时序（用 us 忙等或硬件定时器）
   - 长操作给超时，不无限等
9. 裸机下：驱动不写死循环等待，返回超时错误

### 第 5 步：生成应用层与 UI 层

**App 分层**：`app_main` 只做编排，**不直接调 BSP**；每类硬件能力由一个 App 服务封装：

| App 服务 | 文件 | 对外接口 | 内部调用 |
| --- | --- | --- | --- |
| 温湿度 | `app_tem_hum.c/h` | `app_tem_hum_init`、`app_tem_hum_update`、`app_tem_get`、`app_humi_get` | `bsp_dht11` |
| 状态灯 | `app_status.c/h` | `app_status_init`、`app_status_set_fault` | `bsp_led` |
| 时基 | `app_time.c/h` | `app_time_init`、`app_time_ms_get` | `bsp_delay` |
| 风扇 | `app_fan.c/h` | `app_fan_init`、`app_fan_duty_set` | `bsp_fan` |

**换芯片只改对应 App 服务**（如 DHT11→SHT30 只改 `app_tem_hum.c`），`app_main` 与业务模块不动。

**app_main 只做业务编排**：初始化顺序、周期调度、模块调用；不出现引脚宏、GPIO、BSP 调用。

**裸机**：`app_main.c` 里"初始化 + 超级循环 + 非阻塞调度"，不写 `HAL_Delay` 长阻塞。

**RTOS**：按约定书的任务表生成：

| 任务 | 优先级 | 栈 | 周期/触发 | 职责 |
| --- | --- | --- | --- | --- |
| `TaskSensor` | 中 | 256 word | 100ms | 采集并投递队列 |
| `TaskControl` | 高 | 256 word | 队列触发 | 控制逻辑 |
| `TaskComm` | 低 | 512 word | 事件 | 通信收发 |
| `TaskUI` | 低 | 512 word | 10ms | LVGL 刷新（如用） |

- 队列传结构体，不传裸指针到栈变量
- ISR 里用 `FromISR` API，尽量只置标志/发信号量
- 任务间共享数据用队列/互斥，不用全局裸变量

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

**CMake**：给根 `CMakeLists.txt` + 模块源文件列表 + include 路径 + defines；确认工具链文件与链接脚本。

**Keil**：给分组（BSP/App/UI/Drivers/Middlewares）、include 路径、宏定义（`USE_HAL_DRIVER`、`STM32F103xB`）、C99、MicroLIB。

**验证**：

- CMake：`cmake -B build -G "Ninja"` → `cmake --build build`（工具链可用时）
- Keil：说明"添加文件 → 编译"，并列出易错项（缺启动文件、缺 defines、缺 include）

### 第 7 步：自检与交付

**自检清单**：

```
□ 构建通过（或已说明无法编译的原因）
□ 无混库：同一文件不同时出现 HAL_/GPIO_SetBits
□ 引脚与硬件搭建文档逐条一致
□ 命名符合图1规范（snake_case + 前缀；无驼峰混用）
□ 结构体是 struct xxx，没有 typedef struct
□ 每个变量/结构体成员都有行尾注释
□ 无新增 extern 全局变量；模块状态在 static 结构体中
□ 函数返回统一错误码（bsp_status_t）
□ 无长阻塞（RTOS 任务里无 HAL_Delay 大延时）
□ 共享总线有互斥（RTOS）
□ 中断里只用 FromISR API
□ 配置分层正确：引脚在 BSP/bsp_pin_map.h，业务参数在 App/app_config.h
□ app_main 只 include app_*.h，没有 bsp_*.h / GPIO 调用
□ 其他 App 文件如需直接封装 BSP，可 include BSP 公开头（如 app_tem_hum.c → bsp_dht11.h）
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

**交付说明**：文件清单、如何加入工程、初始化调用顺序、依赖的 BSP 文件、文件作用域变量清单、已知限制。

## 推荐项目结构

```
<project>/
├── CMakeLists.txt              # CMake 根（Keil 工程则无）
├── MDK-ARM/                    # Keil 工程目录（Keil 时）
│   └── <project>.uvprojx
├── Core/                       # 启动、系统、中断
│   ├── main.c
│   ├── stm32f1xx_it.c
│   └── system_stm32f1xx.c
├── Drivers/                    # CMSIS + HAL/StdPeriph（不动）
├── BSP/                        # 板级基础 + 器件驱动（与硬件交互）
│   ├── bsp_pin_map.h           # 所有引脚宏（端口/引脚号）
│   ├── bsp_config.h            # 总线/地址/时序/超时/时钟配置
│   ├── bsp_board.c/h           # 板级初始化：统一调 MX_*（CubeMX 方法1）
│   ├── bsp_delay.c/h
│   ├── bsp_usart.c/h           # 调试串口
│   ├── bsp_i2c.c/h             # 软件/硬件 I2C 总线
│   ├── bsp_spi.c/h
│   ├── bsp_dht11.c/h           # 器件驱动也放这里
│   ├── bsp_oled.c/h
│   └── bsp_esp8266.c/h
├── App/                        # 业务（app_main 编排 + 服务封装 BSP）
│   ├── app_main.c              # 裸机入口 / RTOS 启动（只调 app_* 服务）
│   ├── app_tasks.c             # RTOS 任务（如用）
│   ├── app_system.c/h          # 系统初始化：app_system_init → bsp_board_init
│   ├── app_tem_hum.c/h         # 温湿度服务：封装 bsp_dht11，提供 app_tem_get
│   ├── app_status.c/h          # 状态指示服务：封装 bsp_led
│   ├── app_time.c/h            # 时基服务：封装 bsp_delay
│   ├── app_control.c/h         # 业务策略（只收业务数值）
│   └── app_config.h            # 业务参数（阈值/周期/默认模式），不放引脚
├── UI/                         # GUI 界面（如用 LVGL）
│   ├── ui_init.c/h
│   └── ui_home.c/h
├── Middlewares/                # FreeRTOS / LVGL 等（独立，不依赖 App/BSP）
├── Config/                     # 链接脚本、时钟、全局配置
└── Docs/                       # 约定书、引脚表引用、变更记录
```

## 分层职责（与成熟 MCU 项目一致）

| 层 | 职责 | 允许 | 禁止 |
| --- | --- | --- | --- |
| **app_main（主流程）** | 初始化顺序、调度、模块编排 | 调 App 业务文件（`app_*`）、Middleware API | 直接调 BSP、include `bsp_*.h`、碰 GPIO/寄存器/引脚宏 |
| **App 业务/服务** | 封装 BSP、数据转换、控制策略、状态机 | 调 BSP 函数、include BSP 公开头（如 `bsp_dht11.h`）、用 Middleware | 直接操作 GPIO/寄存器、写引脚宏、把 BSP 类型当对外接口 |
| **BSP** | 与硬件/底层交互：引脚映射、总线、器件驱动、板级配置 | include `Drivers`、操作寄存器/外设、定义引脚宏 | 写业务规则、include App/UI、创建业务任务 |
| **Middleware** | 通用中间件（FreeRTOS、LVGL、FATFS） | 独立编译，只依赖自身移植层 | 依赖 App/BSP 的业务代码；被业务代码污染 |
| **UI** | 界面创建与刷新（基于 LVGL） | 调 Middleware（LVGL）与 App 暴露的更新接口 | 直接读传感器/引脚、做业务计算 |
| **Core** | 启动、时钟、中断入口 | 初始化与中断分发 | 写业务逻辑 |

**依赖方向**：

```
app_main → App 业务（app_tem_hum/app_control…）→ BSP → Drivers
UI → App（消息/回调）
App → Middleware（FreeRTOS/LVGL API）
Middleware 不依赖 App/BSP
BSP 不依赖 Middleware（总线锁用空实现/弱钩子，由 App 在 RTOS 下注入互斥）
```

**解耦规则**：

- **app_main 不碰 BSP**：只 include `app_*.h`，不 include `bsp_*.h`、不调用 `dht11_*`/`bsp_*`
- **其他 App 业务文件可以包含 BSP 头**：如 `app_tem_hum.c` include `bsp_dht11.h`；但 `app_main` 绝对不行
- 温湿度这类能力封装在 `app_tem_hum.c`，对外提供 `app_tem_get()` / `app_humi_get()` / `app_tem_hum_update()`
- 换传感器（DHT11 → SHT30）只改 `app_tem_hum.c` 的 BSP 调用，`app_main` 与业务层不动
- 其他能力同理：状态灯 → `app_status`、时基 → `app_time`、风扇 → `app_fan`
- 推荐让业务层只依赖 App 接口（`app_tem_get`）而不是 BSP 类型；确实需要直接包含 BSP 头时，只允许出现在 `app_main` 之外

**引脚归属**：引脚宏只允许出现在 `BSP/bsp_pin_map.h`，不散落在各模块头文件，更不允许进 App。
`App/app_config.h` 只放业务参数（阈值、采样周期、默认模式）；**"引脚见 App/app_config.h" 是错误写法**。

详细版（含每个文件职责与依赖方向）见 `references/project-structure.md`。

## CubeMX 自动生成工程（方法1）

工程由 CubeMX 生成（有 `.ioc`、`MX_*_Init`）时，采用**方法1**：

1. **保留** `HAL_Init()` / `SystemClock_Config()` 在 `main.c`
2. **外设初始化收进 BSP**：`MX_GPIO_Init` / `MX_USARTx_Init` / `MX_TIMx_Init` / `MX_ADC_Init` 由 `BSP/bsp_board_init()` 统一调用
3. **main 最小化**：

```c
int main(void)
{
    HAL_Init();
    SystemClock_Config();
    app_main_init();      /* 内部 app_system_init() → bsp_board_init() */
    for (;;) {
        app_main_poll();
    }
}
```

4. **App 侧**：新增 `app_system.c/h`，`app_system_init()` 调 `bsp_board_init()`；`app_main_init()` 第一步调它
5. **CubeMX 选项**：Project Manager → Code Generator → 勾选 **Generate peripheral initialization as a pair of .c/.h files**，否则 `MX_*` 都塞在 `main.c`
6. **重新生成**：CubeMX 会重写 `main.c`，用 `git diff` 检查并重新应用"最小 main"补丁；BSP/App 自定义文件不受影响
7. **中断**：`stm32f1xx_it.c` 保留生成的中断入口，ISR 只清标志/收发，不写业务

文件归属与完整步骤见 `references/cubemx-guide.md`。

## 命名规范（项目默认，按图1）

| 对象 | 规则 | 示例 |
| --- | --- | --- |
| 文件 | `bsp_<模块>.c/h`、`app_<对象>.c`、`ui_<屏>.c` | `bsp_dht11.c`、`app_tem_hum.c`、`ui_home.c` |
| 对外函数 | `<模块>_<对象>_<动作>`（对象在前，动作在后） | `bms_cell_voltage_get()`、`dht11_temp_humi_read()` |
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
| 错误码 | `bsp_status_t` + `BSP_*` | `BSP_OK`、`BSP_ERR_TIMEOUT` |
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
 * @file    bsp_dht11.c
 * @brief   DHT11 温湿度传感器驱动（单总线）
 * @author  <团队/作者>
 * @date    2026-03-01
 * @version 1.0.0
 * @note    基于 STM32F103 HAL 库；引脚见 BSP/bsp_pin_map.h
 */
```

**函数（Doxygen）**：

```c
/**
 * @brief  读取一次温湿度
 * @param  p_out 输出数据（温度/湿度/时间戳）
 * @retval BSP_OK 成功；BSP_ERR_TIMEOUT 无响应；BSP_ERR_CRC 校验失败
 * @note   两次读取间隔需 ≥1s；内部使用 bsp_delay_us 实现时序
 */
bsp_status_t dht11_temp_humi_read(struct dht11_data *p_out);
```

**结构体/枚举**：`@brief` 说明用途，成员用行尾注释；结构体用 `struct xxx`，不 typedef。

**变量行注释（强制）**：每个全局/静态/局部变量、结构体成员都要写行尾注释说明作用。

```c
static struct dht11_state {          /* DHT11 模块内部状态 */
    uint8_t is_ready;                /* 1=初始化完成 */
    uint32_t last_read_ms;           /* 上次读取时刻，限制 1s 间隔 */
} s_dht11_state;                     /* 模块状态实例 */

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
| 毫秒延时 | `HAL_Delay` | `DelayMs`（BSP） |
| 微秒延时 | 定时器/`DelayUs`（BSP） | `DelayUs`（BSP） |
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
- **ISR**：只置标志/发信号量，用 `FromISR` 版本
- **延时**：任务里用 `vTaskDelay`/`osDelay`；器件时序用 us 忙等
- **堆**：`configTOTAL_HEAP_SIZE` 至少 8KB（含 LVGL 时 16KB+）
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

- **CMake**：`arm-none-eabi` 工具链文件、`-mcpu=cortex-m3 -mthumb`、链接脚本、`-Wl,--gc-sections`、`-specs=nano.specs`；源文件显式列出或按目录收集；defines 含 `USE_HAL_DRIVER`、`STM32F103xB`
- **Keil**：分组与目录一致；include 路径含 `Core/Inc`、`Drivers/...`、`BSP`、`App`、`UI`、`Middlewares`；C99；MicroLIB；启动文件选对型号
- 生成后把"需要手动做的事"列清楚（Keil 新建工程、添加文件、选启动文件）

## Resources

### references/
- `project-structure.md`：项目结构详解（CMake/Keil × 裸机/RTOS × GUI），目录职责与依赖方向
- `cubemx-guide.md`：CubeMX 方法1（保留 HAL_Init/SystemClock，MX_* 收进 bsp_board，main 最小化，重新生成流程）
- `naming-and-comments.md`：命名规范（图1：snake_case + 前缀、struct 不 typedef、指针前缀）、注释模板、变量行注释、好/坏例子
- `architecture-constraints.md`：生成前架构约束（无 extern 全局/static 状态/接口先行/ISR 共享说明/不用 malloc）、AI 自审清单、文件作用域变量说明
- `build-systems.md`：CMakeLists 模板、工具链、链接脚本、Keil 分组/包含/宏/启动文件
- `rtos-guide.md`：FreeRTOS 任务/队列/互斥/ISR/堆，RT-Thread 与 Zephyr 差异
- `gui-guide.md`：LVGL 移植清单、tick/flush/输入/线程安全、屏幕文件模板
- `driver-patterns.md`：驱动骨架、错误码、超时重试、非阻塞、总线互斥、时序模块写法
- `module-catalog.md`：常见模块（OLED/DHT11/超声波/MPU6050/ESP8266/舵机/继电器/按键/ADC）协议、时序、必备函数、坑点
- `case-study-fan.md`：温控风扇两套生成示例（Keil+裸机 与 CMake+FreeRTOS+LVGL）

### assets/
- `convention-sheet.md`：《工程约定书》模板（结构/命名/注释/构建/集成）
- `driver_template.h` / `driver_template.c`：驱动文件骨架（Doxygen、错误码、配置宏）
- `app_main_bare.c` / `app_main_rtos.c`：裸机与 RTOS 入口模板
- `ui_screen_template.c` / `ui_screen_template.h`：LVGL 屏幕模板
- `CMakeLists.template.txt`：CMake 根模板

## 注意事项

- **必须先问构建/RTOS/GUI**：顺序固定（构建 → 裸机/RTOS → RTOS 类型 → GUI → GUI 框架），别跳
- **约定书未确认不写代码**：结构、命名、注释先定，避免返工
- **接口先行**：先生成 `.h` 并确认，再写 `.c`
- **App 可以用 BSP 头，但 app_main 不行**：`app_tem_hum.c` 可 include `bsp_dht11.h`，`app_main.c` 只能 include `app_*.h`
- **UI 来源先确认**：用户提供设计稿就按图还原；AI 生成先出界面清单让用户确认
- **CubeMX 工程按方法1**：main 只留 HAL_Init/SystemClock/app_main；`MX_*` 收进 `bsp_board_init()`；重新生成后重放 main 补丁
- **结构体不 typedef**：统一 `struct xxx`，函数参数写 `struct xxx *p_out`
- **变量必须行注释**：全局/静态/局部/成员都要说明作用
- **禁止 extern 全局**：模块状态放文件内 `static` 结构体，通过函数访问
- **引脚不自行发挥**：与硬件搭建文档逐条对齐；不一致就停
- **库类型不猜**：检测不到就问；混库是编译失败的头号原因
- **时序敏感模块先解决 us 延时**：DHT11/DS18B20/超声波没有 us 延时就是废代码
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
- App 层出现引脚宏、GPIO 操作或 `#include "bsp_pin_map.h"`（App 只做业务）
- `app_main` 直接 include `bsp_*.h` 或调用 `dht11_*`/`bsp_*`（应先经 App 业务文件）
- 把引脚定义放进 `App/app_config.h`（应在 `BSP/bsp_pin_map.h`）
- 变量/结构体成员没有行尾注释
- 只给 `.c` 不给 `.h`，或接口没确认就写实现
- 文件作用域静态变量给不出存在理由，也不列清单
- 函数命名动作在前（`get_cell_voltage`），不是"模块_对象_动作"
- LVGL 在多个任务里同时操作对象
- 生成 `.c` 但没加进 CMake/Keil 源文件列表
