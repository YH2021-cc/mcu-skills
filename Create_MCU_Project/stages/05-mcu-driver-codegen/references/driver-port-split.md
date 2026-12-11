# 器件驱动：合并模式 vs Driver/Port 分离

## 一、两种模式

| 模式 | 适用 | 结构 | 特点 |
| --- | --- | --- | --- |
| **合并模式** | 单板、单一实现、小项目 | `Components/<dev>/<dev>.c/h`，cfg 里带端口/引脚 | 简单直接，文件少 |
| **分离模式** | 多板、多实现、需复用/测试 | `Components/<dev>/drv_<dev>.h` + `BSP/port_<dev>.c` | Driver 头不碰 HAL/引脚，Port 碰硬件 |

> 默认：小项目用合并模式；一旦出现"换板/换实现/多实例/需要桩测试/被多个项目复用"，改用分离模式。

## 二、分离模式的边界

```
Components/<dev>/drv_<dev>.h      # Driver 接口：对象、ops、能力
Components/<dev>/drv_<dev>.c      # 通用逻辑（可选；纯抽象时可不建）
BSP/port_<dev>.c                  # Port：引脚、GPIO_TypeDef、HAL、ops 实现
BSP/port_<dev>.h                  # 工厂/创建入口（可选）
```

**文件边界**：

| 允许出现在 `drv_<dev>.h` | 不允许出现在 `drv_<dev>.h` |
| --- | --- |
| 设备能力：亮/灭/翻转/设状态 | `GPIO_TypeDef`、引脚宏 |
| 对象类型、`ops` 表、统一入口 | `HAL_GPIO_*`、`stm32f1xx_hal.h` |
| 不透明句柄 `struct drv_<dev>` | 具体板级配置/实例号 |

## 三、示例：LED（分离模式）

```c
/* Components/led/drv_led.h —— 不 include HAL */
#ifndef DRV_LED_H
#define DRV_LED_H

#include <stdint.h>

struct drv_led;

struct drv_led_ops {
    void (*on)(struct drv_led *p_self);
    void (*off)(struct drv_led *p_self);
    void (*toggle)(struct drv_led *p_self);
};

struct drv_led {
    const struct drv_led_ops *ops_ptr;   /* 虚表 */
};

void drv_led_on(struct drv_led *p_self);
void drv_led_off(struct drv_led *p_self);
void drv_led_toggle(struct drv_led *p_self);

#endif /* DRV_LED_H */
```

> 这三个入口可以写成 `static inline` 包装（判空后调 `ops_ptr->on/off/toggle`），这样不需要额外的 `drv_led.c`；模板 `assets/drv_template.h` 就是这种写法。

```c
/* BSP/port_led.c —— 这里才碰 GPIO/HAL */
#include "drv_led.h"
#include "bsp_pin_map.h"
#include "stm32f1xx_hal.h"

struct port_led {
    struct drv_led base;        /* 必须是首成员，便于向上转型 */
    GPIO_TypeDef *port_ptr;     /* 本板端口 */
    uint16_t pin;               /* 本板引脚 */
    uint8_t active_level;       /* 有效电平 */
};

static struct port_led s_port_led;   /* 静态实例，裸机不用 malloc */

static void prv_led_write(struct port_led *p_obj, uint8_t on)
{
    uint8_t level = on ? p_obj->active_level : (uint8_t)!p_obj->active_level;
    bsp_gpio_write(p_obj->port_ptr, p_obj->pin, level);
}

static void prv_led_on(struct drv_led *p_self)
{
    prv_led_write((struct port_led *)p_self, 1U);
}

static void prv_led_off(struct drv_led *p_self)
{
    prv_led_write((struct port_led *)p_self, 0U);
}

static void prv_led_toggle(struct drv_led *p_self)
{
    struct port_led *p_obj = (struct port_led *)p_self;
    uint8_t level = bsp_gpio_read(p_obj->port_ptr, p_obj->pin);
    bsp_gpio_write(p_obj->port_ptr, p_obj->pin, (uint8_t)!level);
}

static const struct drv_led_ops s_led_ops = {
    .on = prv_led_on,
    .off = prv_led_off,
    .toggle = prv_led_toggle,
};

struct drv_led *port_led_create(GPIO_TypeDef *p_port, uint16_t pin, uint8_t active_level)
{
    s_port_led.base.ops_ptr = &s_led_ops;
    s_port_led.port_ptr = p_port;
    s_port_led.pin = pin;
    s_port_led.active_level = active_level;
    return &s_port_led.base;
}
```

```c
/* App 只用 drv_led.h */
#include "drv_led.h"

static struct drv_led *s_p_led;

void app_led_init(void)
{
    s_p_led = port_led_create(PORT_LED_GPIO, PORT_LED_PIN, PORT_LED_ACTIVE_HIGH);
}

void app_led_on(void)
{
    drv_led_on(s_p_led);
}
```

`App` 不 include HAL/引脚宏；Port 负责把 `PORT_LED_GPIO/PIN` 变成真正的 GPIO。

## 四、工厂

分离模式推荐一个**静态工厂**：

```c
struct drv_led *port_led_create(GPIO_TypeDef *p_port, uint16_t pin, uint8_t active_level);
```

- 裸机：工厂内部用 `static struct port_led`，不 malloc
- 多实例：工厂维护静态实例数组，按 id 返回
- 多板：`port_led_create()` 在 `port_led_<board>.c` 里实现，App 只调 `board_led_create()`
- 测试：工厂返回挂桩 ops 的对象，App 代码不变

## 五、什么时候不要分离

- 全工程只有一块板、一种实现、永不替换
- 硬实时最短路径，多一层间接不可接受
- 器件只被一个模块使用，且该模块本身就是 Port

> 不为"看起来有设计模式"而拆；边界成立才拆。

## 六、从合并模式迁移到分离模式

1. 把 `Components/<dev>/<dev>.h` 里的 `GPIO_TypeDef`/pin 字段移到 `struct port_<dev>`（放 BSP）
2. `drv_<dev>.h` 只保留对象/ops/能力
3. `port_<dev>.c` 实现 ops + 工厂
4. App 只 include `drv_<dev>.h`
5. 构建加入 `BSP/port_<dev>.c`，Components 不再直接 include `bsp_pin_map.h`

## 七、自检

- [ ] `drv_<dev>.h` 无 `GPIO_TypeDef`、无引脚宏、无 `HAL_*`
- [ ] Port 文件才 include BSP/HAL
- [ ] App 只 include Driver 头
- [ ] 工厂静态分配，无 malloc
- [ ] 多板/多实现时，替换 Port 不改 App
- [ ] 合并模式仍能一句话说明"Driver+Port 合并"的取舍
