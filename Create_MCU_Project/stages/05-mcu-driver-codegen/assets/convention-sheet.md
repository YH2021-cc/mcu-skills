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
| 注释语言 | [中文 / 英文] |
| 生成日期 | [YYYY-MM-DD] |

## 二、项目结构

```
[按选择填入结构树，参考 references/project-structure.md]
```

## 三、命名规范

| 对象 | 规则 | 示例 |
| --- | --- | --- |
| 文件 | bsp_<模块>.c/h、app_<对象>.c/h | bsp_dht11.c、app_tem_hum.c |
| 对外函数 | <模块>_<对象>_<动作> | dht11_temp_humi_read |
| App 服务函数 | app_<对象>_<动作> | app_tem_get、app_humi_get |
| 初始化 | <模块>_init | dht11_init、app_tem_hum_init |
| 静态函数 | prv_<对象>_<动作> | prv_wait_ready |
| 全局变量 | g_<名> | g_sys_tick_ms |
| 全局指针 | g_p_<描述> | g_p_adc_buffer |
| 静态变量 | s_<名> | s_adc_buf |
| 静态指针 | s_p_<描述> | s_p_uart_handle |
| 局部变量 | 小写下划线 | ret、timeout_ms |
| 局部指针 | p_<描述> | p_data |
| 结构体 | struct <模块>_<对象>（不 typedef） | struct dht11_data |
| 结构体成员 | 小写下划线 + 语义后缀 | voltage_mv |
| 成员指针 | 描述 + _ptr | rx_buf_ptr |
| 枚举 | typedef ... xxx_t | system_mode_t |
| 宏 | 全大写 | DHT11_DATA_PIN |
| 错误码 | bsp_status_t | BSP_ERR_TIMEOUT |
| 任务 | vTask<名> | vTaskSensor |
| UI 对象 | ui_<屏>_<控件> | ui_home_label_temp |

## 四、注释规范

- 文件头：`@file/@brief/@author/@date/@version/@note`
- 函数：`@brief/@param/@retval/@note`
- 结构体/枚举：`@brief` + 成员行尾注释
- 行内：`/* 为什么 */`，不写废话
- 分区：`/* ===== 分区 ===== */`

## 五、配置分层（引脚只在 BSP）

| 文件 | 放什么 | 谁能用 |
| --- | --- | --- |
| `BSP/bsp_pin_map.h` | 所有引脚宏（端口/引脚号） | 仅 BSP |
| `BSP/bsp_config.h` | 总线实例、地址、时序、超时、时钟 | 仅 BSP |
| `App/app_config.h` | 业务参数（阈值、采样周期、默认模式） | App |
| `Middlewares/.../FreeRTOSConfig.h` | 堆、tick、优先级 | Middleware |
| `lv_conf.h` | 色深、显存、字体 | Middleware |

**禁止**：app_main 直接 include `bsp_*.h`/调 BSP；App 层出现引脚宏；App 服务暴露 BSP 类型；BSP 依赖 App 的业务参数。

## 六、构建集成

- CMake：根 `CMakeLists.txt`、工具链文件、链接脚本、启动文件、源文件列表、include、defines
- Keil：分组、Include Paths、Define、C99、MicroLIB、启动文件

## 七、RTOS / GUI 集成

- RTOS：任务表（名称/优先级/栈/周期/职责）、队列、互斥、ISR 规则、堆大小
- GUI：tick 来源、缓冲策略、flush 方式、UI 任务、线程安全规则；**UI 来源（用户提供 / AI 按业务生成）**

## 八、本次生成清单

| # | 文件 | 说明 |
| --- | --- | --- |
| 1 | bsp_xxx.c/h | [模块] |
| 2 | BSP/bsp_pin_map.h | 引脚宏 |
| 3 | BSP/bsp_config.h | 总线/超时配置 |
| 4 | app_main.c | 业务入口 |
| 5 | app_config.h | 业务参数 |
| 6 | CMakeLists.txt | 构建（如选 CMake） |

## 九、确认

- [ ] 结构、命名、注释已确认
- [ ] 构建方式/RTOS/GUI 已确认
- [ ] 引脚来源（硬件搭建文档）已确认
- [ ] 开始生成代码
