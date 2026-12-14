# 示例工程：baremetal-layered（STM32F103 裸机分层）

> 这是作者本机的参考工程 `D:\baremetal-layered`，用来展示文档第 20 章的 **App / Middleware / Driver / Port** 落地方式。
> **新边界**：本示例的 LED/KEY/UART 都是**板级**对象，按新规则可直接留 `Port/`（示例采用旧 `Driver` 接口 + `Port` 实现）；板外芯片（TM1637/SHT30/W25Q64）按新规则放 `Driver/<dev>/drv_<dev>.c/h`。
> 示例原代码使用 `typedef` + 大驼峰函数名；本 skill 默认仍用 **`struct xxx` 不 typedef + snake_case**。下面的“规范化写法”已按本 skill 约定改写。

## 一、工程概况

| 项 | 值 |
| --- | --- |
| 主控 | STM32F103（CubeMX 工程，`stm32-baremetal.ioc`） |
| 构建 | Keil MDK（`MDK-ARM/stm32-baremetal.uvprojx`），VS Code 辅助 |
| 运行 | 裸机超级循环，无 RTOS |
| 中间件 | `notify`（发布/订阅）、`soft_timer`（软定时器）、`shell`（串口命令行） |
| 外设 | LED（PA5）、按键（PA0）、USART1（PA9/PA10，115200） |
| 特点 | Port/BSP 板级实现、旧 Driver 接口示例、App 只编排、Notify 解耦、SysTick 只计数 |

## 二、目录结构（原工程）

```
baremetal-layered/
├── App/
│   ├── app.c / app.h          # App_Init / App_Run 编排
│   ├── app_key.c / .h         # 按键消抖 + Notify_Publish
│   ├── app_led.c / .h         # 订阅按键通知，控制 LED
│   └── app_shell.c / .h       # 注册 shell 命令 led/status
├── Middleware/
│   ├── notify/                # 轻量发布/订阅（静态表，无 malloc）
│   ├── soft_timer/            # 1ms tick 计数 + Poll 回调
│   └── shell/                 # 串口命令行
├── Driver/
│   ├── drv_led.h              # LED 能力接口（无 HAL/引脚）
│   ├── drv_key.h              # 按键“是否按下”接口
│   ├── drv_tick.h             # 毫秒时基接口
│   └── drv_uart.h             # 串口读写接口
├── Port/
│   ├── port.c / port.h        # Port_Init + 各对象 getter
│   ├── port_config.h          # 引脚/极性/UART 配置
│   ├── port_led.c             # drv_led 的 GPIO 实现
│   ├── port_key.c             # drv_key 的 GPIO 实现
│   ├── port_tick.c            # drv_tick → HAL_GetTick + tick hook
│   └── port_uart.c            # drv_uart → HAL_UART
├── Core/
│   ├── Inc/                   # CubeMX 生成头
│   └── Src/                   # main.c、gpio.c、tim.c、it.c
├── Drivers/                   # CMSIS + HAL（厂商库，不动）
├── MDK-ARM/                   # Keil 工程 + 启动文件
└── .vscode/                   # 仅辅助
```

Keil 分组实际是：

```
Application/MDK-ARM          # 启动文件、MDK 相关
Application/User/Core        # CubeMX 生成的 Core：main.c / gpio.c / tim.c / it.c
App                          # 业务层：app.c / app_key / app_led / app_shell
Middleware                   # notify / soft_timer / shell
Port                         # port.c / port_led.c / port_key.c / port_tick.c / port_uart.c
Drivers/STM32F1xx_HAL_Driver # HAL 驱动
Drivers/CMSIS                # CMSIS
```

> 注意：`Application` 是 **CubeMX 自动生成的工程分组**，放启动文件和 `Core/`，**不是**业务层 `App/`。
> 业务层是单独的 `App` 分组；不要因为名字里都有 “App” 就混在一起。

- `Driver/` 只有 `.h`，所以 Keil 不需要单独源文件组
- `Port/` 放所有 `.c` 实现
- `Drivers/` 是厂商 HAL/CMSIS，不是 `Driver/`

## 三、分层与依赖

```
main.c
  → App_Init / App_Run
      → App 模块（app_key / app_led / app_shell）
          → Driver 接口（drv_led.h / drv_key.h / drv_uart.h / drv_tick.h）
              ↑ 由 Port 实现
          → Middleware（notify / soft_timer / shell）
      → Port_Init（创建对象、配引脚）
          → HAL / Drivers
```

规则：

- App 只 include `App/*.h`、`Driver/*.h`、`Middleware/*.h`、`port.h`（取对象/初始化）
- App **不** include HAL、不写 `GPIOA/GPIO_PIN_x`、不 include 其它 App 的内部 `.c`
- Driver **不** include HAL、不出现 `GPIO_TypeDef`/引脚宏
- Port 是唯一碰 HAL/引脚的用户层
- Middleware 不依赖 App/Port，只依赖自己的接口

## 四、关键模式

### 1. Driver：纯接口 + ops

```c
/* Driver/drv_led.h（规范化写法） */
#ifndef DRV_LED_H
#define DRV_LED_H

#include <stdbool.h>

struct drv_led;

struct drv_led_ops {
    void (*on)(struct drv_led *p_self);
    void (*off)(struct drv_led *p_self);
    void (*toggle)(struct drv_led *p_self);
    void (*set)(struct drv_led *p_self, bool on);
};

struct drv_led {
    const struct drv_led_ops *ops_ptr;
};

static inline void drv_led_on(struct drv_led *p_self)
{
    if ((p_self != 0) && (p_self->ops_ptr != 0) && (p_self->ops_ptr->on != 0)) {
        p_self->ops_ptr->on(p_self);
    }
}

/* off/toggle/set 同理 */

#endif
```

要点：

- 接口只描述“灯能做什么”
- 不出现 `GPIO_TypeDef`、`GPIO_PIN_x`、`HAL_*`
- `static inline` 包装省掉 `drv_led.c`
- 换板只换 Port

### 2. Port：派生对象 + 静态实例 + getter

```c
/* Port/port_led.c（规范化写法） */
#include "drv_led.h"
#include "port.h"
#include "port_config.h"

struct port_led {
    struct drv_led base;        /* 首成员，向上转型 */
    GPIO_TypeDef *port_ptr;
    uint16_t pin;
};

static void prv_led_on(struct drv_led *p_self)
{
    struct port_led *p_obj = (struct port_led *)p_self;
    HAL_GPIO_WritePin(p_obj->port_ptr, p_obj->pin, GPIO_PIN_SET);
}

static const struct drv_led_ops s_led_ops = {
    .on = prv_led_on,
    /* ... */
};

static struct port_led s_led = {
    .base = { &s_led_ops },
    .port_ptr = PORT_LED_GPIO_PORT,
    .pin = PORT_LED_GPIO_PIN,
};

void port_led_init(void)
{
    prv_led_off(&s_led.base);
}

struct drv_led *port_led_get(void)
{
    return &s_led.base;
}
```

对应到本 skill 的模板：

- `drv_template.h`：接口
- `port_template.c/h`：Port 板载单例模板（旧接口模型示例）
- 示例用 `Port_Led()` getter；本 skill 可用 `port_led_create()` 工厂，二者等价，工厂更适合多实例/多板

### 3. Port 汇总入口

```c
/* Port/port.h */
void port_init(void);

struct drv_led  *port_led_get(void);
struct drv_key  *port_key_get(void);
struct drv_tick *port_tick_get(void);
struct drv_uart *port_uart_get(void);

void port_set_tick_hook(void (*fn)(void));
void port_tick_hook(void);
```

```c
/* Port/port.c */
void port_init(void)
{
    port_tick_init();
    port_led_init();
    port_key_init();
    port_uart_init();
}
```

- 顺序：时基 → LED → 按键 → 串口
- `port_init()` 是唯一“创建对象”的地方
- App 通过 getter/工厂拿接口，不自己 new

### 4. App 编排：Init 顺序 + Run 轮询

```c
/* App/app.c（规范化写法） */
void app_init(void)
{
    port_init();                 /* 1. 板级对象 */

    soft_timer_init();           /* 2. 中间件 */
    app_event_init();
    port_set_tick_hook(soft_timer_on_tick);

    app_led_init();              /* 3. App 模块 */
    app_key_init();
    app_shell_init();
}

void app_poll(void)
{
    soft_timer_poll();
    app_key_run();
    app_led_run();
    app_shell_run();
}
```

原工程对应 `App_Init()` / `App_Run()`；本 skill 用 `app_main_init()` / `app_main_poll()`。

### 5. App 模块解耦：Notify 发布/订阅

```c
/* app_key.c：只发事实，不 include app_led */
notify_publish(TOPIC_KEY_CLICK, 0U);

/* app_led.c：只订阅，不 include app_key */
notify_subscribe(TOPIC_KEY_CLICK, on_notify, 0);
```

- 按键模块不点名 LED
- LED 模块不关心按键怎么消抖
- 新增响应方只加订阅，不改发布方
- 对应本 skill 的 `references/event-bus.md`

### 6. Middleware：SoftTimer

- `soft_timer_on_tick()` 在 SysTick 里只递减计数
- `soft_timer_poll()` 在主循环里执行到期回调
- 回调不直接在 ISR 里跑业务
- 静态数组，无 malloc

```c
/* ISR 只做计数 */
void SysTick_Handler(void)
{
    HAL_IncTick();
    port_tick_hook();   /* → soft_timer_on_tick */
}
```

### 7. main.c 极简

```c
int main(void)
{
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_TIM4_Init();

    app_init();
    for (;;) {
        app_poll();
    }
}
```

原工程保留 CubeMX 的 `MX_*` 在 `main.c`；本 skill 的 CubeMX 方法1 可把 `MX_*` 收进 `port_board_init()`，两种都可，关键是 **main 不写业务**。

## 五、启动顺序

| 顺序 | 动作 | 说明 |
| --- | --- | --- |
| 1 | `HAL_Init()` / `SystemClock_Config()` | 时钟、HAL 时基 |
| 2 | `MX_GPIO_Init()` / `MX_TIM4_Init()` | CubeMX 外设 |
| 3 | `port_init()` | 创建 LED/KEY/TICK/UART 对象 |
| 4 | `soft_timer_init()` / `app_event_init()` | 中间件 |
| 5 | `port_set_tick_hook(soft_timer_on_tick)` | 把 1ms tick 接到软定时器 |
| 6 | `app_led_init()` / `app_key_init()` / `app_shell_init()` | App 模块 |
| 7 | `for(;;) app_poll()` | 主循环 |

## 六、和本 skill 约定的差异

| 示例工程 | 本 skill 默认 | 说明 |
| --- | --- | --- |
| `typedef struct drv_led drv_led_t;` | `struct drv_led` + `struct drv_led *` | 按你的规范，结构体不 typedef |
| `DrvLed_On()` 大驼峰 | `drv_led_on()` snake_case | 按你的命名规范 |
| `Port_Led()` getter | `port_led_create()` / 板载 Port 对象 | 板载小件可直接 Port；板外芯片用 Driver 句柄 |
| `PORT_LED_GPIO` / `PORT_LED_PIN` | `PORT_LED_GPIO_PORT` / `PORT_LED_GPIO_PIN` | 按你的 CubeMX 风格别名 |
| `typedef struct { ... } port_led_t;` | `struct port_led { ... };` | 不 typedef |
| `#if PORT_LED_ACTIVE_HIGH` | `active_level` 字段或宏 | 编译期极性也可；多实例用字段更灵活 |
| `MX_*` 留在 main.c | 可收进 `port_board_init()` | 两种都行；main 不写业务是底线 |
| `Notify` 用 `uint32_t topic` | `event_id_t` 枚举 + `struct event` | 枚举更防错；小项目 topic 宏也可 |

> 不要照搬示例的 `typedef`/大驼峰；只借鉴 **分层、接口、Port 实现、启动顺序、Notify/SoftTimer 解耦**。

## 七、可借鉴清单

- [x] Driver 头不碰 HAL/引脚，只留 ops/能力
- [x] Port 派生体首成员是基类，静态实例，无 malloc
- [x] `port_init()` 统一创建对象，顺序清晰
- [x] App 只编排 + 业务，不碰 HAL/引脚
- [x] App 模块之间用 Notify 发布/订阅，不互相 include
- [x] SysTick 只计数，业务回主循环
- [x] Middleware 独立（notify/soft_timer/shell）
- [x] `main.c` 极简
- [x] Keil 分组按 `Application`（启动/Core）、`App`（业务）、`Middleware`、`Port`、`Drivers` 划分
- [x] `Driver/` 只有接口 `.h`；`Drivers/` 才是厂商库

## 八、落地到新项目时

1. 先建 `Driver/<dev>/drv_<dev>.h`（只写能力/ops）
2. 再建 `Port/port_<board>.c/h`（板载小件：LED/按键/蜂鸣器/BSP 总线）；板外芯片用 `Driver/drv_<dev>.c/h` 句柄
3. `Port/port_config.h` 放引脚/极性/实例/波特率
4. `App/app_<模块>.c` 只 include Driver + Port 工厂声明
5. `App/app.c` 写 `app_init` 顺序 + `app_poll`
6. `Middleware/` 放 notify/soft_timer/shell
7. `main.c` 只 `HAL_Init/Clock/MX_*` + `app_init` + `while app_poll`
8. 用 `references/module-boundaries.md` 四条自检
9. 用 `references/host-testing.md` 给纯逻辑加 host 测试

## 九、参考文件

- 本机示例：`D:\baremetal-layered`
- 关键文件：`Driver/drv_led.h`、`Port/port_led.c`、`Port/port.c`、`App/app.c`、`App/app_key.c`、`App/app_led.c`、`Middleware/notify/notify.c`、`Middleware/soft_timer/soft_timer.c`、`Core/Src/main.c`
- 本 skill 对应模板：`assets/drv_template.h`、`assets/port_template.c/h`、`assets/app_main_bare.c`
