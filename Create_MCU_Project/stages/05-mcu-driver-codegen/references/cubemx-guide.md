# CubeMX 自动生成工程处理（方法1）

**方法1**：保留 `HAL_Init()` 与 `SystemClock_Config()` 在 `main.c`；把 `MX_xxx_Init()` 收进 Port；`main` 只调 `app_main`。

## 一、原则

| 原则 | 说明 |
| --- | --- |
| `.ioc` 是唯一配置源 | 外设参数在 CubeMX 里改，生成后不要手改 `MX_*` 函数体 |
| main 最小化 | 只留 `HAL_Init` + `SystemClock_Config` + `app_main_init` + 循环 `app_main_poll` |
| 外设初始化归 Port | `MX_GPIO_Init/MX_USARTx_Init/MX_TIMx_Init/MX_ADC_Init/...` 由 `port_board_init()` 统一调用 |
| App 不直接碰 Port | `app_main` 调 `app_system_init()`，由它调 `port_board_init()` |
| 中断入口归 Core | `stm32f1xx_it.c` 保留 CubeMX 生成的中断函数，ISR 不写业务 |

## 二、CubeMX 生成选项

Project Manager → Code Generator：

- ✅ **Generate peripheral initialization as a pair of .c/.h files**（必须开，否则 `MX_*` 都塞在 `main.c`，无法干净拆分）
- ✅ Keep User Code when re-generating
- ✅ Generate Under Root（目录不要嵌套过深）

## 三、文件归属

| 文件 | 归属 | 处理 |
| --- | --- | --- |
| `Core/Src/main.c` | Core | 改造成最小 main（只调 app_main） |
| `Core/Src/gpio.c` / `usart.c` / `tim.c` / `adc.c` / `i2c.c` | Core（CubeMX） | 保留，不手改函数体 |
| `Core/Src/stm32f1xx_it.c` | Core | 保留中断入口 |
| `Port/port_board.c/h` | Port | `port_board_init()` 调 `MX_*` + 板级初始化 |
| `App/app_system.c/h` | App | `app_system_init()` → `port_board_init()` |

## 四、main.c 目标形态

```c
#include "main.h"
#include "app_main.h"

int main(void)
{
    HAL_Init();
    SystemClock_Config();

    app_main_init();          /* 内部先 app_system_init()，再各 App 服务 */

    app_main_poll();
    for (;;) {
        app_main_poll();
    }
}
```

> `MX_GPIO_Init()` 等**不再出现在 main.c**。

## 五、Port/port_board.c

```c
#include "port_board.h"
#include "gpio.h"
#include "usart.h"
#include "tim.h"
#include "adc.h"

void port_board_init(void)
{
    MX_GPIO_Init();     /* CubeMX 生成：引脚/时钟 */
    MX_USART2_UART_Init();  /* 调试串口 */
    MX_TIM4_Init();     /* PWM 定时器 */
    MX_ADC1_Init();     /* ADC */
}
```

- 只在 `port_board_init()` 里调 `MX_*`，避免重复初始化
- `MX_*` 函数体不手改；要改配置回 CubeMX
- 需要补充的 GPIO（如状态灯）可放 `port_led_init()`，由 App 服务调用

## 六、App/app_system.c

```c
#include "app_system.h"
#include "port_board.h"

void app_system_init(void)
{
    port_board_init();
}
```

`app_main_init()` 第一句调 `app_system_init()`，再初始化各业务服务。

## 七、中断处理

- CubeMX 生成的 `USART2_IRQHandler` / `TIM4_IRQHandler` 保留在 `Core/Src/stm32f1xx_it.c`
- ISR 内只清标志、收发一字节、发信号量；协议解析放 App/Port 的回调
- 用户回调放 Port（如 `port_usart_rx_callback`）或 App，不在生成的 IRQHandler 里写业务

## 八、重新生成流程

1. CubeMX 改配置 → Generate Code
2. `git diff` 看改了哪些生成文件
3. `main.c` 会被重写回带 `MX_*` 的版本 → **重新应用"最小 main"补丁**
4. `port_board.c` / `app_*.c` / `port_*.c` 自定义文件不受影响（前提：不在 `Core/` 里写自定义代码）
5. 编译验证（CMake / Keil）
6. 提交时把"最小 main 补丁"单独提交，便于下次重放

## 九、常见坑

| 现象 | 原因 | 处理 |
| --- | --- | --- |
| 重新生成后 main 又变长 | CubeMX 重写 main.c | 重新应用最小 main |
| 外设初始化两次 | main 调了 MX，Port 又调一次 | 只保留 Port 一处 |
| 找不到 `MX_*` 原型 | 没开"pair .c/.h" | 打开选项重新生成 |
| 业务代码丢 | 写在 `Core/` 生成文件里 | 业务只写 Port/Driver/App |
| Port 里改引脚不生效 | 引脚在 `.ioc` 里 | 改 `.ioc` 重新生成 |
| 中断里调 App | IRQHandler 写了业务 | 移到任务/主循环 |

## 十、检查清单

- [ ] `.ioc` 已保存，生成选项开了 pair .c/.h
- [ ] main.c 只含 HAL_Init/SystemClock_Config/app_main
- [ ] `MX_*` 只在 `port_board_init()` 调用
- [ ] `app_main_init()` 先调 `app_system_init()`
- [ ] App 文件不出现 `MX_*` / `HAL_GPIO_*`
- [ ] ISR 不写业务
- [ ] 重新生成后 main 补丁已重放
