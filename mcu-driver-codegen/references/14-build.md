# 构建与工程配置

> 构建方式必须是用户选择的 CMake 或 ARM-MDK 之一；不能同时生成两套。无论哪种，都生成 DEBUG 和 RELEASE。

## 1. 目录

### CMake

```text
Project/
└── CMake/
    ├── CMakeLists.txt
    └── CMakePresets.json        # Debug/Release 配置
```

- `Project/MDK-ARM/` 不存在。
- 从 `Project/CMake` 作为 source dir：`cmake --preset debug -S Project/CMake`；或 `cmake -S Project/CMake -B build/Debug -DCMAKE_BUILD_TYPE=Debug`。
- `CMakePresets.template.json` 默认 generator 为 `Ninja`；实际工具链不同则改 generator 和 `CMAKE_MAKE_PROGRAM`。
- 源路径使用 `${CMAKE_CURRENT_LIST_DIR}/../..` 指向工程根。
- 默认 **C99**；仅在约定书确认工具链支持并需要 C11 特性时改为 C11。不要把 `_Static_assert`/`_Alignas` 无条件写进 C99 工程。

### ARM-MDK

```text
Project/
└── MDK-ARM/
    ├── <project>.uvprojx        # 仅 Keil/DFP/器件包版本明确时生成
    └── README.md                # 无法确认版本时生成工程设置说明
```

- `Project/CMake/` 不存在。
- 工程中建 DEBUG/RELEASE 两个 target（或至少两套配置），两套都可构建。
- 分组：`app`、`common`、`middleware`（含 `middleware/lvgl`、`middleware/freertos`、`middleware/lwip`、`middleware/fatfs` 等核心平台库源）、`drivers`、`bsp`、`third_party`（其他独立外部库）、`ui/generated`、`ui/generated/ui_screens`、`ui/custom`、`ui/ui_kit`（仅使用组件及依赖）、`Drivers`、`Core`、`Application`（启动）。
- Include paths 覆盖所有层与 `ui/lv_conf.h` 所在目录。
- **不能确认 Keil 版本/DFP 时不得伪造 `.uvprojx`**：生成 `Project/MDK-ARM/README.md`，写清分组、文件、include、宏、启动文件、链接脚本、DEBUG/RELEASE target 和下载设置；由用户在 Keil 中建立工程。已有 Keil 工程优先复用。
- 模板：`assets/keil-setup-template.md`（README 形式）和 `assets/CMakePresets.template.json`。

## 2. 源文件与库

- 显式列出源文件或按目录收集；不要把测试/PC 桩打进目标固件。
- `Core/` 启动/系统/中断；`Drivers/` 厂商库；`common/` 公共基础；`third_party/` 其他独立外部库；`ui/` UI 源码；`middleware/lvgl/`、`middleware/freertos/`、`middleware/lwip/`、`middleware/fatfs/` 等核心平台库上游源码。
- `third_party` 与 `middleware/` 下核心平台库源码都不改；版本/来源/License 在约定书写清。
- 没有使用的库不要加入构建；RTOS/网络/文件系统/LVGL 由前置选择决定。
- **第三方库目录必须在下载后裁剪**：仅保留当前固件实际链接的源文件及其 include 头文件、LICENSE/README/版本标识；删除 examples/demos/tests/docs/未用平台/未用组件和未用源文件；生成 `docs/library-prune.json`，不得保留整库只靠构建排除。
- UI 源码加入构建：`ui/generated/*.c`、`ui/generated/ui_screens/*.c`、`ui/custom/*.c`、`ui/ui_kit/*.c`；LVGL 加入 `middleware/lvgl/src/**/*.c`；FreeRTOS/LwIP/FatFs 按各自 port 层和源文件加入；`lv_conf.h` 位于 `ui/`。
- GUI 工程定义 `APP_USE_GUI=1`；启动顺序为 BSP/LVGL port → `ui_init()` → `app_init()`。
- CMake 和 Keil 都必须包含 `-Wall -Wextra`（建议 `-Werror`），目标 0 警告。

## 3. DEBUG / RELEASE

| 配置 | 宏 | 优化 | 说明 |
| --- | --- | --- | --- |
| DEBUG | `DEBUG=1`（可选 `APP_DEBUG=1`） | `-Og`/`-O0` + `-g3` | 保留断言/日志，便于调试 |
| RELEASE | `RELEASE=1`、`NDEBUG` | `-Os`/`-O2` | 关闭调试输出，保留错误处理 |

- 不要只在 DEBUG 能编译；两套都验证。
- 调试日志可裁剪；RELEASE 不保留大量 `printf`/调试代码。
- 库/驱动在两种配置下都不能改变行为契约。

## 4. 厂商库与启动

- 空项目：获取对应 MCU/库的启动文件、链接脚本、系统时钟文件、芯片头文件、HAL/标准库；记录版本/来源。
- CubeMX 工程：复用现有 `Core/`、`Drivers/`、启动/链接配置；不要覆盖生成区。
- 启动文件/链接脚本与型号容量匹配；例如 STM32F103C8 用 `startup_stm32f103xb.s`。
- 源文件中不能混用 HAL 与标准库 API。
- 如果使用标准库，链接/宏/头文件路径按标准库方案配置，不强行套 HAL 的 `USE_HAL_DRIVER`。

## 5. 典型 CMake 要点

```cmake
# 仅示意；实际按 MCU/库类型补充厂商源文件
set(PROJECT_ROOT ${CMAKE_CURRENT_LIST_DIR}/../..)

set(APP_SRC
    ${PROJECT_ROOT}/Core/Src/main.c
    ${PROJECT_ROOT}/Core/Src/stm32f1xx_it.c
    ${PROJECT_ROOT}/app/app_main.c
    ${PROJECT_ROOT}/common/err.c
    ${PROJECT_ROOT}/bsp/board/board.c
    ${PROJECT_ROOT}/bsp/bsp_gpio.c
    ${PROJECT_ROOT}/bsp/bsp_uart.c
    # ...
)

add_executable(${PROJECT_NAME}.elf ${APP_SRC})

target_include_directories(${PROJECT_NAME}.elf PRIVATE
    ${PROJECT_ROOT}/Core/Inc
    ${PROJECT_ROOT}/app
    ${PROJECT_ROOT}/common
    ${PROJECT_ROOT}/middleware
    ${PROJECT_ROOT}/drivers
    ${PROJECT_ROOT}/bsp
    ${PROJECT_ROOT}/bsp/board
    ${PROJECT_ROOT}/third_party
    ${PROJECT_ROOT}/ui
    ${PROJECT_ROOT}/ui/generated
    ${PROJECT_ROOT}/ui/generated/ui_screens
    ${PROJECT_ROOT}/ui/custom
    ${PROJECT_ROOT}/ui/ui_kit
    ${PROJECT_ROOT}/middleware/lvgl
    ${PROJECT_ROOT}/middleware/lvgl/src
    ${PROJECT_ROOT}/middleware/lvgl/include
    # ${PROJECT_ROOT}/middleware/freertos/include（再按 port 补 portable 目录）
    # ${PROJECT_ROOT}/middleware/lwip/src/include
    # ${PROJECT_ROOT}/middleware/fatfs
    # 厂商库 include、其他 third_party include ...
)

target_compile_options(${PROJECT_NAME}.elf PRIVATE
    -mcpu=cortex-m3 -mthumb
    -Wall -Wextra
)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(${PROJECT_NAME}.elf PRIVATE DEBUG=1)
    target_compile_options(${PROJECT_NAME}.elf PRIVATE -Og -g3)
else()
    target_compile_definitions(${PROJECT_NAME}.elf PRIVATE RELEASE=1 NDEBUG)
    target_compile_options(${PROJECT_NAME}.elf PRIVATE -Os)
endif()
```

- 实际模板见 `assets/CMakeLists.template.txt`，presets 模板见 `assets/CMakePresets.template.json`。
- 不要同时生成 `Project/MDK-ARM`。
- README 模板见 `assets/keil-setup-template.md`；不能确认 Keil/DFP 时用它代替 `.uvprojx`。

## 6. 生成后检查

- [ ] 启动文件/链接脚本/系统文件/头文件来源正确
- [ ] 只生成 CMake 或 MDK 一种构建
- [ ] C 标准已按约定书确认（默认 C99）
- [ ] ARM-MDK 若未确认 Keil/DFP，生成 README 而不是伪造 `.uvprojx`
- [ ] DEBUG/RELEASE 都能编译
- [ ] `-Wall -Wextra` 0 警告（建议 `-Werror`）
- [ ] 源文件/启动/库/宏/include 完整
- [ ] 未把测试桩/PC 代码编进目标
- [ ] UI 生成区 `ui/generated` 与手写区 `ui/custom` 已分开，构建包含 generated/custom/ui_kit
- [ ] `ui/ui_kit/` 只含使用组件（含依赖），未使用组件未复制、未加入构建
- [ ] LVGL 源码在 `middleware/lvgl/`，`lv_conf.h` 在 `ui/`；GUI 工程有 `APP_USE_GUI=1` 且启动顺序正确
- [ ] `third_party` 与 `middleware/` 下核心平台库的版本/来源/License 有记录
- [ ] map 检查 Flash/RAM 预算
- [ ] 没有混用 HAL/标准库
