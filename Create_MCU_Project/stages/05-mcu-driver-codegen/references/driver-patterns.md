# 器件驱动模式（旧 Driver 接口 + Port 实现，兼容参考）

> **旧模型**：`Driver/drv_<dev>.h` 只描述能力；`Port/port_<dev>.c` 碰 HAL/引脚并实现 ops。
> **新项目默认**：`Port` = BSP 板级；`Driver/<dev>/drv_<dev>.c/h` = 板外芯片驱动；状态在调用方句柄；见 `driver-port-split.md` + `driver_handle_template.c/h`。
> 用 C 结构体 + 函数指针实现"对象"，不依赖 C++；延时必须用硬件延时（DWT/TIM/SysTick），禁止软件空循环。
> **引脚别名必须拆成 `<名>_GPIO_PORT` / `<名>_GPIO_PIN` 两个宏；禁止把端口/引脚打包成任何结构体；Port GPIO 接口参数是 `(GPIO_TypeDef *p_port, uint16_t pin)`。**

## 一、Driver 接口（不碰 HAL/引脚）

```c
/* Driver/dht11/drv_dht11.h */
#ifndef DRV_DHT11_H
#define DRV_DHT11_H

#include <stdint.h>
#include "port_common.h"   /* port_status_t */

struct drv_dht11;

struct dht11_data {
    float temp_c;       /* 温度，单位℃ */
    float humi_pct;     /* 湿度，单位%RH */
    uint32_t tick_ms;   /* 采样时间戳，单位 ms */
};

struct drv_dht11_ops {
    port_status_t (*init)(struct drv_dht11 *p_self);
    port_status_t (*read)(struct drv_dht11 *p_self, struct dht11_data *p_out);
};

struct drv_dht11 {
    const struct drv_dht11_ops *ops_ptr;   /* 虚表 */
};

static inline port_status_t drv_dht11_init(struct drv_dht11 *p_self)
{
    if ((p_self == 0) || (p_self->ops_ptr == 0) || (p_self->ops_ptr->init == 0)) {
        return PORT_ERR_PARAM;
    }
    return p_self->ops_ptr->init(p_self);
}

static inline port_status_t drv_dht11_read(struct drv_dht11 *p_self, struct dht11_data *p_out)
{
    if ((p_self == 0) || (p_self->ops_ptr == 0) || (p_self->ops_ptr->read == 0) || (p_out == 0)) {
        return PORT_ERR_PARAM;
    }
    return p_self->ops_ptr->read(p_self, p_out);
}

#endif /* DRV_DHT11_H */
```

**边界**：这个头文件不允许出现 `GPIO_TypeDef`、引脚宏、`stm32f1xx_hal.h`、具体实例号。

## 二、Port 实现 + 静态工厂

```c
/* Port/port_dht11.c */
#include "drv_dht11.h"
#include "port_dht11.h"
#include "port_pin_map.h"
#include "port_gpio.h"
#include "port_delay.h"

struct port_dht11 {
    struct drv_dht11 base;          /* 必须是首成员，便于向上转型 */
    GPIO_TypeDef *data_port_ptr;    /* 本板数据脚端口 */
    uint16_t data_pin;              /* 本板数据脚引脚 */
    uint32_t timeout_ms;            /* 单次等待超时 */
    uint8_t is_ready;               /* 1=初始化完成 */
};

static struct port_dht11 s_port_dht11;   /* 静态实例，裸机禁止 malloc */

static port_status_t prv_dht11_init(struct drv_dht11 *p_self)
{
    struct port_dht11 *p_obj = (struct port_dht11 *)p_self;

    port_gpio_init_output_od(p_obj->data_port_ptr, p_obj->data_pin);
    port_delay_ms(1000U);   /* 上电稳定，硬件延时 */
    p_obj->is_ready = 1U;
    return PORT_OK;
}

static port_status_t prv_dht11_read(struct drv_dht11 *p_self, struct dht11_data *p_out)
{
    struct port_dht11 *p_obj = (struct port_dht11 *)p_self;

    if (p_obj->is_ready == 0U) {
        return PORT_ERR_NOT_READY;
    }
    /* 位时序用 port_delay_us()，所有等待带 timeout_ms */
    /* ... 读 40 bit，填 p_out->temp_c/humi_pct/tick_ms ... */
    return PORT_OK;
}

static const struct drv_dht11_ops s_dht11_ops = {
    .init = prv_dht11_init,
    .read = prv_dht11_read,
};

struct drv_dht11 *port_dht11_create(void)
{
    s_port_dht11.base.ops_ptr = &s_dht11_ops;
    s_port_dht11.data_port_ptr = DHT11_DATA_GPIO_PORT;
    s_port_dht11.data_pin = DHT11_DATA_GPIO_PIN;
    s_port_dht11.timeout_ms = 10U;
    s_port_dht11.is_ready = 0U;
    return &s_port_dht11.base;
}
```

```c
/* Port/port_dht11.h：不出现引脚/HAL */
#ifndef PORT_DHT11_H
#define PORT_DHT11_H

struct drv_dht11;
struct drv_dht11 *port_dht11_create(void);

#endif
```

## 三、App 使用

```c
/* App/app_tem_hum.c */
#include "drv_dht11.h"
#include "port_dht11.h"

static struct drv_dht11 *s_p_dht11;   /* 只依赖 Driver 接口 */

port_status_t app_tem_hum_init(void)
{
    s_p_dht11 = port_dht11_create();
    return drv_dht11_init(s_p_dht11);
}

port_status_t app_tem_hum_update(struct dht11_data *p_out)
{
    return drv_dht11_read(s_p_dht11, p_out);
}
```

- App 不 include HAL/引脚宏（工厂参数由 App 传入，或由 `Port` 内集中配置）
- 若引脚属于 Port 配置，可把 `port_dht11_create()` 改成无参，内部读 `Port/port_pin_map.h`

## 四、多实例

```c
static struct port_dht11 s_room;
static struct port_dht11 s_out;

struct drv_dht11 *port_dht11_create_room(void);   /* 工厂内部填不同 port/pin */
struct drv_dht11 *port_dht11_create_out(void);
```

- 工厂内部用静态实例数组，不 malloc
- 每个实例 ops 可相同，状态/引脚独立
- 多实例大小计入 `Docs/memory-budget.md`

## 五、硬件访问与超时

- 总线：`port_i2c_*` / `port_spi_*` / `port_usart_*`，Port 内部负责锁
- 延时：`port_delay_us()` / `port_delay_ms()`，禁止软件空循环
- 所有等待带超时，返回 `PORT_ERR_TIMEOUT`
- 器件未初始化返回 `PORT_ERR_NOT_READY`
- 参数错误返回 `PORT_ERR_PARAM`

## 六、错误码

```c
typedef enum {
    PORT_OK = 0,          /* 成功 */
    PORT_ERR_PARAM,       /* 参数错误 */
    PORT_ERR_TIMEOUT,     /* 超时 */
    PORT_ERR_IO,          /* 总线/IO 错误 */
    PORT_ERR_NOT_READY,   /* 未初始化 */
    PORT_ERR_CRC          /* 校验失败 */
} port_status_t;
```

## 七、配置分层

| 配置 | 放哪 |
| --- | --- |
| 引脚别名 | `Port/port_pin_map.h`（如 `DHT11_DATA_GPIO_PORT` + `DHT11_DATA_GPIO_PIN`） |
| 总线/超时默认值 | `Port/port_config.h` |
| 实例配置 | `Port/port_<dev>.c` 的静态实例/工厂参数；`drv_<dev>.h` 不出现引脚 |
| 业务参数 | `App/app_config.h` |

## 八、自检

- [ ] 本文是旧模型；新项目看 driver-port-split.md：Port=BSP、Driver=板外芯片、句柄模式
- [ ] Port 文件才 include HAL/`port_pin_map.h`
- [ ] App 只 include Driver 头，不直接操作 GPIO
- [ ] 旧模型参考：ops 表 `static const`；新项目 Driver 状态在调用方句柄（见 driver-port-split）
- [ ] 引脚用 `_GPIO_PORT` / `_GPIO_PIN` 两个别名，无引脚结构体
- [ ] 位时序用 `port_delay_us()`，所有等待有超时
- [ ] 多实例状态独立，大小计入内存预算
- [ ] 模块边界四条自检通过
