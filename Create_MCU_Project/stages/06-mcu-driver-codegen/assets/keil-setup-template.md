# ARM-MDK / Keil 工程设置（无法确认 Keil/DFP 版本时生成本文件）

> 用途：在无法确认 Keil MDK 版本、Device Family Pack/器件包版本、启动文件路径时，
> 不伪造 `.uvprojx`，而用本文件指导用户在 Keil 中建立工程。
> 能确认版本时可以直接生成 `<project>.uvprojx`，但必须写清版本依据。

## 1. 目标器件与工具链

- MCU：[型号/封装]
- Keil MDK 版本：[版本；无法确认时填“用户提供”]
- Device Family Pack：[名称/版本；无法确认时填“用户提供”]
- 编译器：ARM Compiler [5/6]
- C 标准：[C99 / C11]（默认 C99）

## 2. 启动与系统文件

- 启动文件：[startup_xxx.s]
- 链接脚本：[xxx.sct / xxx.ld]
- 系统文件：[system_xxx.c]
- 芯片头文件：[厂商/路径]
- 厂商库：[HAL/标准库/寄存器库；版本/来源]

## 3. 源文件分组

按以下分组添加文件：

- `Application`：启动/初始化（如需要）
- `Core`：`Core/Src`
- `Drivers`：`Drivers/`（厂商库）
- `common`：`common/*.c`
- `app`：`app/*.c`
- `middleware`：`middleware/*.c`（含 `middleware/lvgl/src/**/*.c`、`middleware/freertos/...`、`middleware/lwip/...`、`middleware/fatfs/...` 等核心平台库源码；RTOS/网络/文件系统的 port 层按工程需要加入）
- `drivers`：`drivers/**/*.c`
- `bsp`：`bsp/**/*.c`
- `third_party`：按已选 TinyUSB/mbedTLS/其他独立库加入（核心平台库不在此）
- `ui/generated`：`ui/generated/*.c`（`ui_init`、`ui_events`、`ui_widgets`）
- `ui/generated/ui_screens`：`ui/generated/ui_screens/*.c`（一屏一文件）
- `ui/custom`：`ui/custom/*.c`（用户手写，生成器不覆盖）
- `ui/ui_kit`：只复制实际使用组件（含依赖）的 `ui_comp_*.c/h`、`ui_theme.*`，并生成裁剪后的 `ui_kit.h`；把该目录的 `.c` 加入工程。**未使用组件必须从 `ui/ui_kit/` 删除，不要加入工程**。

## 4. Include 路径

- `Core/Inc`
- `common`
- `app`
- `middleware`
- `drivers`（以及各设备子目录）
- `bsp`
- `bsp/board`
- `third_party`（TinyUSB/mbedTLS/其他独立库，按需要）
- `ui`（需要 GUI 时；这里有唯一一份 `lv_conf.h`）
- `ui/generated`
- `ui/generated/ui_screens`
- `ui/custom`
- `ui/ui_kit`（使用组件库时）
- `middleware/lvgl`、`middleware/lvgl/src`、`middleware/lvgl/include`（LVGL 源码在此；按版本确认公开 include 目录）
- `middleware/freertos/include` 及对应 port 目录、`middleware/lwip/src/include`、`middleware/fatfs`（按需要）
- `Drivers/...` 厂商库 include
- `third_party/<name>/...` 其他独立库 include（按需要）

## 5. 宏定义

- 调试/发布宏：`DEBUG=1` / `RELEASE=1, NDEBUG`
- 厂商库/芯片宏：如 `USE_HAL_DRIVER`、`STM32F103xB`（按实际）
- GUI 配置：使用 `ui/lv_conf.h` 时加 `LV_CONF_INCLUDE_SIMPLE` 和 `APP_USE_GUI=1`（并通过 include path 指向 `ui`）
- 堆栈/RTOS 配置宏：按实际

## 6. DEBUG / RELEASE target

建议建立两个 target（或两个配置）：

| 配置 | 宏 | 优化 | 说明 |
| --- | --- | --- | --- |
| DEBUG | `DEBUG=1` | 低优化 + 调试信息 | 保留断言/日志 |
| RELEASE | `RELEASE=1`, `NDEBUG` | 优化 | 关闭大量调试输出 |

两套都要能编译，不要只验证 DEBUG。

## 7. 构建选项与检查

- 打开 `-Wall -Wextra`（ARMCC/AC6 对应选项按工具链设置），目标 0 警告。
- 确认启动文件/链接脚本容量与 MCU Flash/RAM 匹配。
- 不要把 `tests/` 或 PC 桩加入固件 target。
- 不要同时存在 `Project/CMake/`。
- 首次编译后检查 map：Flash/RAM/栈/堆预算。

## 8. 如由用户提供 `.uvprojx`

- 优先复用用户工程，不覆盖其 device/pack/编译选项。
- 只新增本项目的组、文件、include、宏和 DEBUG/RELEASE 配置。
- 在交付说明中写明哪些项目设置由用户确认。
