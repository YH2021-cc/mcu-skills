# Host 测试（PC 上跑纯逻辑）

> 目的：不接硬件，先验证状态机、协议解析、显示格式化、按键消抖、ops 分发等纯逻辑。
> 不替代硬件联调；但能挡住大部分"逻辑写错"的低级问题。

## 一、目录结构

```
tests/
└── host/
    ├── hal_stub/
    │   ├── stm32f1xx_hal.h      # 最小 HAL 桩
    │   └── hal_stub.c           # HAL 函数空实现/可控状态
    ├── fake/
    │   ├── fake_gpio.h/.c       # 可控 GPIO 读写
    │   └── fake_ops.h/.c        # 假 ops（驱动/设备）
    ├── test_state_machine.c
    ├── test_key_debounce.c
    ├── test_display_format.c
    └── run_host_tests.ps1       # 一键编译+运行
```

## 二、测什么

| 适合 host 测 | 不适合 host 测 |
| --- | --- |
| 状态机迁移 | 真实 GPIO 时序 |
| 协议组帧/解析 | 真实 UART 中断 |
| 显示内容格式化 | 屏幕刷新/亮度 |
| 按键消抖算法 | 真实按键抖动 |
| ops 分发/多态调用 | 硬件电气特性 |

## 三、HAL 桩

只实现代码真正调用的 HAL 符号：

```c
/* tests/host/hal_stub/stm32f1xx_hal.h */
#ifndef STM32F1XX_HAL_H
#define STM32F1XX_HAL_H
#include <stdint.h>

typedef struct { volatile uint32_t CRL, CRH, IDR, ODR, BSRR, BRR, LCKR; } GPIO_TypeDef;
typedef enum { GPIO_PIN_RESET = 0, GPIO_PIN_SET = 1 } GPIO_PinState;
typedef struct { uint32_t Pin, Mode, Pull, Speed; } GPIO_InitTypeDef;

#define GPIOA ((GPIO_TypeDef *)0x40010800UL)
#define GPIOB ((GPIO_TypeDef *)0x40010C00UL)
#define GPIO_PIN_0 ((uint16_t)0x0001)
/* ...按需补齐 */

void HAL_GPIO_Init(GPIO_TypeDef *port, GPIO_InitTypeDef *init);
void HAL_GPIO_WritePin(GPIO_TypeDef *port, uint16_t pin, GPIO_PinState state);
GPIO_PinState HAL_GPIO_ReadPin(GPIO_TypeDef *port, uint16_t pin);
#endif
```

`hal_stub.c` 可用一个数组记录写引脚历史，供断言：

```c
void HAL_GPIO_WritePin(GPIO_TypeDef *port, uint16_t pin, GPIO_PinState state)
{
    g_last_port = port;
    g_last_pin = pin;
    g_last_state = state;
}
```

## 四、纯逻辑测试示例

```c
/* tests/host/test_state_machine.c */
#include <assert.h>
#include <stdio.h>
#include "app_example.h"

int main(void)
{
    app_example_init();

    /* 初始应为 IDLE */
    assert(app_example_state_get() == APP_EXAMPLE_IDLE);

    /* 这里通过 fake 注入按键事件，断言状态迁移 */
    printf("test_state_machine: PASS\n");
    return 0;
}
```

如果状态机函数依赖按键/显示/蜂鸣器服务，用 fake 实现替换：

```c
app_status_t app_keys_poll(struct app_key_event *p_event) { /* 返回预设事件 */ }
app_status_t app_display_show_idle(void) { return APP_OK; }
```

> 只替换被测模块的依赖，不要为了测试改生产代码；必要时把纯逻辑抽成独立函数/文件。

## 五、编译与运行

```bash
gcc -std=c11 -Wall -Wextra \
    -Itests/host/hal_stub -Itests/host/fake \
    -IPort -IApp -IDriver \
    tests/host/test_state_machine.c \
    tests/host/hal_stub/hal_stub.c \
    App/app_example.c ... \
    -o build/test_state_machine

./build/test_state_machine
```

Windows PowerShell 一键脚本见 `assets/run_host_tests.ps1`。

> 不需要 Makefile；CMake/Keil 仍负责目标工程，host 测试只是独立 gcc 命令。

## 六、测试与目标工程隔离

- `tests/host` 不加入 Keil/CMake 目标工程
- 桩文件只放 `tests/host`，不污染 `Drivers/`
- 被测 `.c` 直接编译进来，不复制一份
- fake 依赖通过链接替换（同名符号）或接口注入

## 七、自检

- [ ] 纯逻辑（状态机/协议/格式化/消抖）有 host 测试
- [ ] HAL 桩只实现用到的符号
- [ ] fake 可控，能注入按下/释放/错误
- [ ] 测试不依赖真实硬件
- [ ] 测试代码不进目标固件
- [ ] `run_host_tests.ps1` 能一键编译+运行
