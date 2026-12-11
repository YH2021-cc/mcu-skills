# 构建系统集成（CMake / Keil）

## 一、CMake

### 1. 根 CMakeLists.txt 模板

```cmake
cmake_minimum_required(VERSION 3.20)
project(fw C ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# 工具链（arm-none-eabi）
set(CMAKE_TOOLCHAIN_FILE ${CMAKE_SOURCE_DIR}/cmake/arm-none-eabi.cmake)

# 源文件：显式列出，避免把无关文件编进来
set(APP_SRC
    Core/main.c
    Core/stm32f1xx_it.c
    Core/system_stm32f1xx.c
    App/app_main.c
    App/app_tasks.c
    Port/port_gpio.c
    Port/port_delay.c
    Port/port_usart.c
    Port/port_i2c.c
    Port/port_led.c
    Port/port_dht11.c
    Port/port_bh1750.c
    Port/port_oled.c
)

# 按需追加 RTOS / GUI
# list(APPEND APP_SRC Middleware/FreeRTOS/Source/*.c)

# 可裁剪：每模块独立 target_sources / OBJECT 库；
# 若改为 OBJECT 库，把对应 .c 从 APP_SRC 移除，避免重复编译
# add_library(port_dht11 OBJECT Port/port_dht11.c)
# add_library(port_core OBJECT Port/port_gpio.c Port/port_delay.c Port/port_usart.c)

add_executable(${PROJECT_NAME}.elf ${APP_SRC})

target_include_directories(${PROJECT_NAME}.elf PRIVATE
    Core/Inc
    App
    Port
    Driver
    Drivers/CMSIS/Include
    Drivers/CMSIS/Device/ST/STM32F1xx/Include
    Drivers/STM32F1xx_HAL_Driver/Inc
    # Middleware/FreeRTOS/Source/include
    # Middleware/lvgl
)

target_compile_definitions(${PROJECT_NAME}.elf PRIVATE
    USE_HAL_DRIVER
    STM32F103xB
)

target_compile_options(${PROJECT_NAME}.elf PRIVATE
    -mcpu=cortex-m3 -mthumb
    -Wall -Wextra
    -ffunction-sections -fdata-sections
)

target_link_options(${PROJECT_NAME}.elf PRIVATE
    -T${CMAKE_SOURCE_DIR}/Config/STM32F103C8Tx_FLASH.ld
    -Wl,--gc-sections
    -specs=nano.specs
    -specs=nosys.specs
    -u _printf_float   # 需要 printf 浮点时
)

# 生成 bin/hex（可选）
add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${PROJECT_NAME}.elf> ${PROJECT_NAME}.bin
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${PROJECT_NAME}.elf>
)
```

### 2. 工具链文件 `cmake/arm-none-eabi.cmake`

```cmake
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)
set(CMAKE_C_COMPILER arm-none-eabi-gcc)
set(CMAKE_ASM_COMPILER arm-none-eabi-gcc)
set(CMAKE_OBJCOPY arm-none-eabi-objcopy)
set(CMAKE_SIZE arm-none-eabi-size)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
```

### 3. 关键点

- **启动文件**：`startup_stm32f103xb.s` 要在源列表里，否则链接报 `Reset_Handler` 未定义
- **链接脚本**：F103C8T6 是 64KB Flash / 20KB RAM，脚本别用大容量型号
- **defines**：HAL 必须 `USE_HAL_DRIVER`；型号宏 `STM32F103xB`
- **HAL 源文件**：要么把 `Drivers/STM32F1xx_HAL_Driver/Src/*.c` 全加，要么按需加（GPIO/RCC/UART/TIM/ADC）
- **RTOS**：加 `FreeRTOS/Source`、`portable/GCC/ARM_CM3`、`heap_4.c`、`FreeRTOSConfig.h`
- **LVGL**：加 `lvgl/src/**/*.c`（可用 `file(GLOB_RECURSE)`），include `lvgl`
- **编译验证**：有工具链时跑 `cmake -B build -G Ninja && cmake --build build`；没有就说明无法验证

## 二、Keil MDK

### 1. 工程分组（Project 窗口）

```
Application   : Core/main.c, Core/stm32f1xx_it.c, App/*.c（含 app_event.c 如用）
Driver        : Driver/<dev>/*.c（仅 Driver 通用逻辑；接口为 drv_<dev>.h）
Port          : Port/*.c（板级：引脚/总线/延时/port_<dev>.c 实现）
Drivers       : CMSIS, STM32F1xx_HAL_Driver（或 StdPeriph）
Middleware    : FreeRTOS（如用）、lvgl（如用）
Doc           : 可选
tests/host    : 不加入目标工程
```

> 每个器件一个子分组（`Driver/dht11`、`Port/port_led`），移除分组即可裁剪；不要把所有 `.c` 堆在一个组里。

### 2. Options for Target 必设项

| 页签 | 设置 |
| --- | --- |
| Device | STM32F103C8（按实际型号） |
| Target | Xtal 8MHz；Use MicroLIB（可选） |
| C/C++ | C99；Optimization `-O1` 或 `-Os`；Include Paths 见下 |
| C/C++ → Define | `USE_HAL_DRIVER`、`STM32F103xB`（HAL）；无 HAL 则不加 |
| Debug | ST-Link Debugger；SWD；Flash Download 选对算法 |
| Linker | 使用默认 scatter 或指定 `.sct` |

**Include Paths**：

```
Core/Inc
App
Port
Driver
UI
Drivers/CMSIS/Include
Drivers/CMSIS/Device/ST/STM32F1xx/Include
Drivers/STM32F1xx_HAL_Driver/Inc
Middleware/FreeRTOS/Source/include
Middleware/FreeRTOS/Source/portable/RVDS/ARM_CM3
Middleware/lvgl
```

### 3. 启动文件

- HAL 工程用 `startup_stm32f103xb.s`（Startup 分组）
- 型号容量不同要换对应启动文件（C8=64KB 用 `_xb`）

### 4. 添加生成文件

1. 右键分组 → Add Existing Files
2. 把新 `Port/port_*.c`、`Port/port_<dev>.c` 加到 `Port` 组；`Driver/<器件>/drv_<器件>.c`（如有通用逻辑）加到 `Driver` 组；接口 `.h` 不必加文件，靠 Include Paths
3. 头文件加入 Include Paths（`Port`、`Driver`、`App` 目录级，不是逐个文件）
4. 编译，看是否有 `undefined symbol`（多半是没加 .c 或没加 include）
5. 看 `.map`：Flash/RAM 是否超预算（F103C8T6：64KB/20KB）

## 三、两种构建的差异速查

| 项 | CMake | Keil |
| --- | --- | --- |
| 源文件 | `add_executable` 显式列 | 分组 Add Files |
| 头文件路径 | `target_include_directories` | Options → C/C++ → Include Paths |
| 宏定义 | `target_compile_definitions` | Options → C/C++ → Define |
| 优化 | `-O2/-Os` | Options → C/C++ → Optimization |
| 启动文件 | 源列表 | Startup 分组 |
| 链接脚本 | `-T xxx.ld` | Linker → Scatter File |
| 库 | `-specs=nano.specs` | Use MicroLIB |
| 生成物 | `elf/bin/hex` | `axf/hex` |

## 四、生成后的检查

- [ ] 启动文件在工程里
- [ ] 链接脚本/Scatter 与型号匹配
- [ ] include 路径覆盖 `App`、`Port`
- [ ] defines 与库类型一致（HAL 才加 `USE_HAL_DRIVER`）
- [ ] 所有生成的 `.c` 已加入构建
- [ ] RTOS/GUI 的源与配置目录已加入
