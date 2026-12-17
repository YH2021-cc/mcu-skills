# 前置工作（代码生成前必须问完）

> 依据 `代码生成.md` 的“前置工作”。顺序不能跳：**运行方式 → 底层库 → GUI → 项目形态/库来源 → 构建方式**。回答写入《工程约定书》，用户确认后再生成代码。

## 1. 裸机还是 RTOS

先问：

> 这个项目使用裸机还是操作系统？

- **裸机**：记录“裸机”，不询问 RTOS 版本。
- **操作系统**：先列出常用 RTOS 让用户选，再列出当前官方 **LTS 版本**让用户选。
  - 常见候选：FreeRTOS、Zephyr、RT-Thread。
  - 版本必须以官方发布页/本地安装为准；不要凭空编造版本号。
  - 可参考的 LTS 例子：FreeRTOS 10.5.1 LTS、Zephyr 3.7.0 LTS（生成前重新确认官方当前 LTS，不要默认最新非 LTS）。
  - 只接受 LTS；用户选择非 LTS 时提示并要求更换为 LTS。
  - 记录：RTOS 名称、LTS 版本、来源/License、配置位置（通常 `middleware/<rtos>/` + `middleware/rtos/` 适配）。

### DEBUG 与 RELEASE

无论裸机还是 RTOS，都必须生成两套构建配置：

- `DEBUG`：调试符号、断言/日志可开、低优化。
- `RELEASE`：优化、关闭调试输出、保留错误记录。

两套都必须能够编译，不能只交付其中一套。

## 2. HAL 还是标准库

根据硬件选型里的 MCU 判断支持情况：

| 情况 | 处理 |
| --- | --- |
| MCU 同时支持 HAL 和标准库 | 询问用户选择 HAL 或标准库 |
| 只支持 HAL | 默认 HAL，告知用户 |
| 只支持标准库/寄存器库 | 默认标准库/寄存器库，告知用户 |
| 支持情况不明确或两者都不支持 | 停止，要求用户提供 MCU 资料或指定库 |

- 已有 CubeMX 工程已使用 HAL：优先沿用，不要偷偷改成标准库。
- 一个工程内不能混用 HAL 和标准库 API。
- 记录底层库类型、版本/来源、是否已有工程；空项目还需要启动文件/链接脚本/时钟配置来源。

## 3. 是否使用 GUI

**先看需求文档**：

- 需求文档不需要 GUI：默认不使用，不再问 LVGL。
- 需要 GUI：
  1. 询问是否使用 **LVGL**；
  2. 让用户选择 **LVGL 版本**（记录版本/来源/License）；
  3. 让用户选择 UI 来源：
     - 用户提供设计（截图/设计稿/交互说明）
     - 根据需求自动设计（先出界面清单/关键屏幕说明给用户确认）
  4. UI 相关内容放 `ui/`：生成区 `ui/generated/`、手写区 `ui/custom/`、组件库 `ui/ui_kit/`、资源与 `lv_conf.h`；
  5. **LVGL 源码放 `middleware/lvgl/`，不要放 `ui/` 或 `third_party/`**；
  6. 采用 GUI Guider 风格的 `generated/` + `custom/` 目录和屏幕/对象/回调组织；不得直接使用其非免费工具或复制其受限产物。

不使用 GUI 时，不生成 `ui/` 或 UI 依赖；不要为了“以后可能用”提前塞一个 LVGL 空壳。

## 4. 空项目还是已有工程

### 4.1 空项目

HAL/标准库、RTOS、LVGL 等先从官方来源或本机获取：

1. 优先使用本机已安装的官方包/工程模板；
2. 其次从官方发布渠道获取；
3. 记录：库名、版本、来源 URL/包名、License、存放目录（LVGL/FreeRTOS/LwIP/FatFs 等核心平台库放 `middleware/<name>/`，其他外部库放 `third_party/`，厂商库放 `Drivers/`）；
4. 获取失败或网络不可用：告诉用户失败原因，让用户提供压缩包/路径，并给出建议版本；
5. **不得伪造“已下载/已安装”**，也不得生成无法编译的假库。

空项目还要确认：启动文件、链接脚本、系统时钟文件、芯片头文件从何处获取；这些随 MCU/库类型决定。

### 4.2 已有工程（CubeMX 或类似）

- 复用已有 `Core/`、`Drivers/`、`.ioc` 生成文件、HAL/标准库工程；
- 不覆盖 CubeMX 的 `main.c` 生成区与 `stm32f1xx_it.c` 生成区；只改用户代码区或在明确约定的位置加 `bsp_init()`/`app_main()`；
- RTOS/LVGL 等第三方库由用户提供或确认来源；
- 先检测目录/构建文件，再决定把新代码放哪里；
- 如果已有工程使用旧架构，先问用户是否迁移，不静默大规模重排。

## 5. 构建方式与 C 标准

让用户选择：

- **CMake**：`Project/CMake/CMakeLists.txt`；不生成 `Project/MDK-ARM/`
- **ARM-MDK（Keil）**：`Project/MDK-ARM/<project>.uvprojx`；不生成 `Project/CMake/`

C 标准默认 **C99**（兼容 Keil/STM32 常用工程）；如果用户/已有工程明确使用 C11 且工具链支持，可改为 C11。C11 的 `_Static_assert`、`_Alignas`、`_Generic` 不能默认使用；C99 工程用编译期数组断言等替代。

ARM-MDK 工程策略：

- 能确认 Keil 版本、Device Family Pack/器件包版本、启动文件时，才生成 `<project>.uvprojx`；
- 无法确认时，生成 `Project/MDK-ARM/README.md`（工程分组、include、宏、启动文件、DEBUG/RELEASE target、链接脚本、下载设置），不得伪造无法打开的 `.uvprojx`；
- 用户提供的 Keil 工程优先沿用，不覆盖其工程设置。

记录 DEBUG/RELEASE 两套配置、C 标准、Keil 工程策略。CMake/ARM-MDK 不能同时存在，避免构建来源冲突。

## 6. 其他必须对齐的信息

- MCU 型号、封装、Flash/RAM、时钟源、晶振频率
- 引脚表（来自硬件搭建文档；不擅自改脚）
- 外设实例/总线：UART 数量、I2C 数量、SPI 数量、DMA 通道、ADC/PWM/定时器/外部中断
- 板载/板外器件清单：板载 LED/按键/蜂鸣器归 BSP；板外芯片归 drivers
- 功能模块/服务/状态机边界（来自功能拆解）
- 现有工程中已有的命名/错误码/注释风格

## 7. 确认门

在用户确认以下内容前不写代码：

- [ ] 裸机/RTOS + LTS 版本（如适用）
- [ ] HAL/标准库
- [ ] 是否 GUI；如使用，LVGL 版本与 UI 来源
- [ ] 空项目/已有工程；库来源/版本/获取失败的处理
- [ ] CMake 或 ARM-MDK；C 标准（默认 C99）；Keil 工程是否可生成/需 README
- [ ] DEBUG 与 RELEASE 两套配置
- [ ] switch/default 策略（状态枚举是否用 `-Wswitch` 省略 default）
- [ ] 目录、命名、错误码、OOP/状态机策略
- [ ] 引脚/外设/板载与板外器件边界
