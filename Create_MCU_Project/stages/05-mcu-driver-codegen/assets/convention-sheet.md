# 工程约定书（生成代码前必须确认）

## 一、工程基本信息

| 项 | 选择 |
| --- | --- |
| 工程名 | [project] |
| 工程来源 | [新建 / CubeMX 生成（方法1）/ 已有工程] |
| 主控 | [STM32F103C8T6] |
| 底层库 | [HAL / StdPeriph / LL]（检测或指定） |
| 构建方式 | [CMake / Keil / 两者] |
| 运行方式 | [裸机 / RTOS] |
| RTOS | [FreeRTOS / RT-Thread / Zephyr / 无] |
| GUI | [LVGL / emWin / TouchGFX / 无] |
| UI 来源 | [用户提供设计稿 / AI 按业务功能生成 / 无] |
| 命名规范 | [项目规范（snake_case + 前缀，struct 不 typedef）/ 自定义] |
| 驱动边界 | [Port=BSP / Driver=板外芯片（句柄）] |
| 注释语言 | [中文 / 英文] |
| 生成日期 | [YYYY-MM-DD] |

## 二、项目结构

```
[按选择填入结构树，参考 references/project-structure.md]
```

## 三、命名规范

| 对象 | 规则 | 示例 |
| --- | --- | --- |
| 文件 | Driver/<dev>/drv_<对象>.c/h、Port/port_*.c/h、Common/common_*.c/h、app_<对象>.c/h | drv_sht30.c、port_pin_map.h、common_crc.c、app_tem_hum.c |
| 对外函数 | <模块>_<对象>_<动作> | dht11_read |
| App 服务函数 | app_<对象>_<动作> | app_tem_get、app_humi_get |
| 初始化 | <模块>_init | dht11_init、app_tem_hum_init |
| 静态函数 | prv_<对象>_<动作> | prv_dht11_read |
| 全局变量 | g_<名> | g_sys_tick_ms |
| 全局指针 | g_p_<描述> | g_p_adc_buffer |
| 静态变量 | s_<名> | s_adc_buf |
| 静态指针 | s_p_<描述> | s_p_uart_handle |
| 局部变量 | 小写下划线 | ret、timeout_ms |
| 局部指针 | p_<描述> | p_data |
| 结构体 | struct <模块>_<对象>（不 typedef） | struct drv_sht30 / struct port_display |
| 结构体成员 | 小写下划线 + 语义后缀 | voltage_mv |
| 成员指针 | 描述 + _ptr | ops_ptr、cfg_ptr |
| 枚举 | typedef ... xxx_t | system_mode_t |
| 宏 | 全大写 | DHT11_DATA_PIN |
| 错误码 | port_status_t | PORT_ERR_TIMEOUT |
| 任务 | vTask<名> | vTaskSensor |
| UI 对象 | ui_<屏>_<控件> | ui_home_label_temp |

## 四、注释规范

- 文件头：`@file/@brief/@author/@date/@version/@note`
- 函数：`@brief/@param/@retval/@note`
- 结构体/枚举：`@brief` + 成员行尾注释
- 行内：`/* 为什么 */`，不写废话
- 分区：`/* ===== 分区 ===== */`

## 五、配置分层（引脚只在 Port）

| 文件 | 放什么 | 谁能用 |
| --- | --- | --- |
| `Port/port_pin_map.h` | 引脚别名 `<名>_GPIO_PORT` / `<名>_GPIO_PIN` | 只允许 Port `.c` 使用；Driver 头禁止，App 不引用 |
| `Port/port_config.h` | 总线实例、地址、时序、超时、时钟 | Port |
| `App/app_config.h` | 业务参数（阈值、采样周期、默认模式） | App |
| `Driver/<dev>/drv_<dev>.c/h` | 板外芯片句柄/驱动实现；实例由 App/Port 持有 | Driver/App |
| `Port/port_<device>.c/h` | 板载小件（LED/按键/蜂鸣器）或 BSP 总线；不写芯片协议 | Port |
| `Docs/module-boundaries.md` | 模块职责、启动顺序表、可裁剪说明 | 全体 |
| `tests/host/` | 纯逻辑测试、HAL 桩、fake | 测试；不进目标固件 |
| `ThirdParty/FreeRTOS/FreeRTOSConfig.h` | 堆、tick、优先级 | ThirdParty/适配层 |
| `ThirdParty/lvgl/lv_conf.h` | 色深、显存、字体 | ThirdParty/适配层 |
| `Common/` | 自写无硬件工具（ringbuf/CRC） | 任何层 |
| `Docs/memory-budget.md` | Flash/RAM/栈/堆/实例预算 | 全体 |

**禁止**：app_main 直接 include `port_*.h`/`drv_*.h` 或调 Port/Driver；App 层直接操作 GPIO/散落引脚宏；把引脚打包成 `bsp_gpio_t` 结构体；Driver 定义引脚宏/写业务/写 `static struct` 实例；Port 写芯片协议/业务；Middleware/Common 写业务或依赖 HAL；`drv_<dev>.h` 出现 HAL/引脚。

### 内存与延时

- 写代码前填 `Docs/memory-budget.md`：RAM ≤70%、Flash ≤80%
- 内存足够 **且** 有多实例/可替换/桩测试/跨板需求之一 → Driver 句柄/对象；单实现/硬实时直接调用；**只用 C，禁止 C++**
- 裸机禁止 `malloc/free`；RTOS 优先静态创建
- 延时必须基于 DWT/TIM/SysTick；禁止软件空循环/`__NOP` 校准
- GPIO 接口参数必须是 `(GPIO_TypeDef *p_port, uint16_t pin)`；禁止 `bsp_gpio_t` 结构体

## 六、模块边界与启动顺序

**驱动边界**：☑ Port=BSP（板级）　☑ Driver=板外芯片（句柄）　☐ 旧接口/Port 模型（仅兼容）

**模块边界四条**（每条必须能回答）：

- [ ] 一句话说清模块负责什么、不负责什么
- [ ] 关掉该模块 `.c` 能链接，或只需少量桩
- [ ] 新人只读一个 `.h` 会用
- [ ] 改内部实现不必改其他模块 `.c`

**启动顺序表**：

| 顺序 | 初始化 | 依赖 | 说明 |
| --- | --- | --- | --- |
| 1 | `port_board_init()` | HAL/时钟 | 板级时钟、GPIO、延时 |
| 2 | `app_time_init()` | port_board | 1ms 时基 |
| 3 | `app_<服务>_init()` | Port/Driver | 每个服务按依赖排序 |
| 4 | `app_<业务>_init()` | 服务 | 状态机/策略最后 |
| 5 | `app_main_poll()` | 全部 | 进入超级循环/任务 |

**解耦手段**：☐ 无（直接调用）　☐ 事件总线（`references/event-bus.md`）　☐ 工厂（多实例/多板）

**Host 测试**：☐ 无　☐ 纯逻辑 `gcc + HAL 桩`（`tests/host/test_*.c`）

## 七、构建集成

- CMake：根 `CMakeLists.txt`、工具链文件、链接脚本、启动文件、源文件列表、include、defines；**每模块独立 `target_sources`/OBJECT 库**
- Keil：分组、Include Paths、Define、C99、MicroLIB、启动文件；**每模块一个分组**
- 可裁剪：移除某模块 `.c` + 桩，确认能链接

## 八、RTOS / GUI 集成

- RTOS：任务表（名称/优先级/栈/周期/职责）、队列、互斥、ISR 规则、堆大小、**资源归属矩阵（外设 → 所有者任务）**
- ISR 规则：只做硬读写 + `FromISR` 投递，不跑完整业务状态机
- GUI：tick 来源、缓冲策略、flush 方式、UI 任务、线程安全规则；**UI 来源（用户提供 / AI 按业务生成）**

## 九、本次生成清单

| # | 文件 | 说明 |
| --- | --- | --- |
| 1 | Driver/<dev>/drv_<dev>.c/h | 板外芯片驱动（句柄，不碰 HAL/引脚） |
| 2 | Port/port_*.c/h | BSP 板级：引脚/时钟/MSP/总线/片内 Flash/板载小件 |
| 3 | Common/common_*.c/h | 自写无硬件工具（ringbuf/CRC，如用） |
| 4 | ThirdParty/<lib>/ | 外部库（不改上游、锁版本，如用） |
| 5 | Port/port_gpio.c/h | GPIO 抽象 |
| 6 | Port/port_delay.c/h | 硬件延时（DWT/TIM/SysTick） |
| 7 | Port/port_pin_map.h | 引脚别名（PORT/PIN） |
| 8 | Port/port_config.h | 总线/超时配置 |
| 9 | app_main.c | 业务入口 |
| 10 | app_config.h | 业务参数 |
| 11 | Docs/module-boundaries.md | 模块边界/启动顺序/可裁剪 |
| 12 | Docs/memory-budget.md | 内存预估 |
| 13 | tests/host/test_*.c + 桩 | 纯逻辑 host 测试（如启用） |
| 14 | CMakeLists.txt | 构建（如选 CMake） |

## 十、确认

- [ ] 结构、命名、注释已确认
- [ ] 构建方式/RTOS/GUI 已确认
- [ ] 驱动边界已确认：Port=BSP；Driver=板外芯片；Driver 实例由 App/Port 持有
- [ ] 模块边界四条 + 启动顺序表已确认
- [ ] 事件总线/工厂是否启用已确认
- [ ] Host 测试范围已确认
- [ ] 引脚来源（硬件搭建文档）已确认
- [ ] 内存预估已确认（RAM ≤70%、Flash ≤80%）
- [ ] 延时方案已确认（DWT/TIM/SysTick，无软件延时）
- [ ] 动态内存策略已确认（裸机禁止；RTOS 静态优先）
- [ ] 开始生成代码
