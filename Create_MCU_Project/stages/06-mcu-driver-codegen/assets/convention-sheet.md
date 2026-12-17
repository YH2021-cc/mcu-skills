# 工程约定书（代码生成前必须确认）

## 一、前置选择

| 项 | 选择 |
| --- | --- |
| 工程名 | [ProjectName] |
| MCU | [型号/封装/Flash/RAM] |
| 运行方式 | [裸机 / RTOS] |
| RTOS | [名称，无则填“无”]；**LTS 版本**：[版本] |
| 底层库 | [HAL / 标准库]；版本/来源：[...] |
| 是否 GUI | [是 / 否] |
| GUI 框架 | [LVGL / 其他 / 无] |
| LVGL 版本 | [版本，无则填“无”] |
| UI 来源 | [用户提供设计 / AI 根据需求设计 / 无] |
| 项目形态 | [空项目 / CubeMX 或已有工程] |
| 第三方库来源 | [本机 / 网络 / 用户提供] |
| 构建方式 | [CMake / ARM-MDK] |
| C 标准 | [C99（默认）/ C11]；工具链支持依据：[...] |
| ARM-MDK 策略 | [生成 .uvprojx（Keil/DFP 版本：...）/ 生成 README（版本未知）] |
| DEBUG/RELEASE | [两套都生成；确认] |
| 状态枚举 switch 策略 | [default 兜底 / 省略 default + 范围检查 + -Wswitch] |
| 代码规范 | 本 skill 命名/注释/错误码/OOP/状态机 |

## 二、目录树

```text
[按 references/02-architecture.md 填入本项目目录]
```

## 三、引脚与外设实例

| 功能 | MCU 外设/实例 | 引脚 | DMA | 说明 |
| --- | --- | --- | --- | --- |
| UART DEBUG | UARTx | TX/RX | TX/RX 通道 |  |
| I2C SENSOR | I2Cx | SCL/SDA | 可选 |  |
| SPI FLASH | SPIx | SCK/MISO/MOSI/CS | 可选 |  |
| 板载 LED/KEY | ... | ... | - |  |
| 板外器件 | ... | ... | ... |  |

- 引脚来自硬件搭建文档；BSP 使用统一 ID 管理多个实例。
- 板载 LED/按键/蜂鸣器归 BSP；板外芯片归 drivers。

## 四、分层与模块

| 层 | 文件/模块 | 责任人/说明 |
| --- | --- | --- |
| app | ... | 业务状态机/任务/服务 |
| common | ... | 公共错误码/纯类型（无上层依赖） |
| middleware | ... | 硬件无关能力/适配；核心平台库 `lvgl/`、`freertos/`、`lwip/`、`fatfs/`（版本） |
| drivers | ... | 板外芯片 |
| bsp | ... | GPIO/UART/SPI/I2C/ADC/PWM/TIM/EXTI/DMA/Clock/IRQ/Flash |
| third_party | ... | TinyUSB/mbedTLS 等其他独立库（核心平台库不在 third_party） |
| ui | ... | `generated/` + `custom/`、ui_kit、资源、`lv_conf.h` |

## 五、错误码/命名/注释

- 统一错误码：`err_t`（`ERR_OK=0`），模板 `assets/err.h`/`err.c`，生成到 `common/err.h`、`common/err.c`
- 命名：`07-naming.md`；类型 `_t`，结构体 tag `_s`，`g_/s_/p_` 前缀
- 注释：Doxygen，函数写契约/线程/ISR 安全性
- 驱动/上层不暴露 HAL 状态；BSP 内部映射

## 六、OOP / 状态机策略

- OOP：仅在多实例/多实现/测试替身/跨板需求时使用；静态分配；回调带 `p_ctx`
- 状态机：[enum+switch / 表驱动 / 状态 ops / HSM]；理由：[...]
- 状态枚举 switch：按前置选择固定 default/`-Wswitch` 策略
- 事件队列容量/满策略：[...]
- 并发策略：[裸机主循环 / RTOS 单一所有者任务 / ...]

## 七、构建与库

- CMake 或 ARM-MDK 二选一；路径 `Project/...`
- C 标准：C99/C11；Keil/DFP 版本是否足以生成 `.uvprojx`
- DEBUG/RELEASE 两套；CMakePresets 或 Keil 两套 target
- vendor 库/启动/链接来源；common/err 来源
- third_party 与 middleware 核心平台库版本/来源/License；UI generated/custom 规则；`ui_kit/` 仅使用组件（含依赖）；事件总线/模块边界规则
- CMake/Keil include paths、宏、源文件分组
- 是否输出 `docs/memory-budget.md` 与 map 检查结果

## 八、验证计划

- [ ] DEBUG/RELEASE 编译 0 警告
- [ ] host 测试（如启用）
- [ ] `check_layers.ps1` 边界检查通过
- [ ] 代码审查 + 防御式编程自检
- [ ] 上板测试：串口日志/示波器/逻辑分析仪
- [ ] map 检查 Flash/RAM

## 九、确认

- [ ] 前置问题全部回答
- [ ] 目录/分层/实例管理确认
- [ ] 命名/注释/错误码/状态机/OOP 确认
- [ ] 库版本/来源/License 确认
- [ ] CMake 或 ARM-MDK 确认；C 标准确认；Keil 工程策略确认
- [ ] switch/default 策略确认
- [ ] DEBUG/RELEASE 两套确认
- [ ] 引脚表与硬件搭建文档一致
- [ ] 用户确认后才生成代码
