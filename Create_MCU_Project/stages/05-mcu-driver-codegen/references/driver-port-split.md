# BSP（Port）与 Driver 的边界

> 本文替换旧版“Driver 接口 + Port 实现”的默认模式。
> **Port = BSP 板级层**：引脚、时钟、NVIC/MSP、总线、片内 Flash、板载 LED/按键/蜂鸣器。
> **Driver = 板外芯片驱动层**：TM1637、SHT30、W25Q64、ESP8266 等；只依赖 Port 的总线/GPIO，不碰 HAL。

## 一、目录与术语映射

| 笔记术语 | 本 skill 目录 | 放什么 |
| --- | --- | --- |
| `bsp/` | `Port/` | 引脚、时钟、MSP、总线、片内 Flash、板载小件 |
| `drivers/` | `Driver/` | 板外芯片驱动：`drv_<dev>.c/h` |
| `middleware/` | `Middleware/` | 自己写的通用组件：notify、soft_timer、shell |
| `common/` | `Common/` | 自己写的无硬件工具：环形缓冲、CRC |
| `third_party/` | `ThirdParty/` | 外部库：MultiButton、FreeRTOS、LVGL；不改上游 |
| `HAL/CMSIS` | `Drivers/` | 厂商库；只有 Port 可 include |

> `Driver/`（单数）是板外芯片驱动，`Drivers/`（复数）是 ST HAL/CMSIS，两个目录不要混。

## 二、板载 vs 板外

| 对象 | 放哪 | 理由 |
| --- | --- | --- |
| 引脚、时钟、NVIC、DMA、`HAL_*_MspInit` | `Port/` | 板级差异 |
| 片内 Flash | `Port/port_flash.c` | 芯片/板级资源 |
| 板载 LED、按键、蜂鸣器 | `Port/` | 板子固有 |
| TM1637、SHT30、W25Q64、ESP8266 | `Driver/` | 板外芯片/模块，可换型号 |
| 环形缓冲、CRC | `Common/` | 自己写的通用工具 |
| MultiButton、FreeRTOS、LVGL | `ThirdParty/` | 外部库 |

## 三、Driver 默认：句柄模式，不用 static 实例

```c
/* Driver/sht30/drv_sht30.h —— 不 include HAL/引脚 */
#ifndef DRV_SHT30_H
#define DRV_SHT30_H

#include <stdint.h>
#include "drv_common.h"

struct port_i2c;   /* 只依赖 Port 的总线接口 */

struct drv_sht30 {
    struct port_i2c *bus_ptr;   /* I2C 总线 */
    uint8_t addr7;              /* 7 位地址 */
    uint8_t is_ready;           /* 1=初始化完成 */
};

port_status_t drv_sht30_init(struct drv_sht30 *p_dev, struct port_i2c *p_bus, uint8_t addr7);
port_status_t drv_sht30_read(struct drv_sht30 *p_dev, float *p_temp, float *p_humi);

#endif
```

```c
/* Driver/sht30/drv_sht30.c */
#include "drv_sht30.h"
#include "port_i2c.h"
#include "port_delay.h"

static const uint8_t s_cmd_read[2] = { 0xE3, 0xE5 };   /* 只读常量表 */

port_status_t drv_sht30_init(struct drv_sht30 *p_dev, struct port_i2c *p_bus, uint8_t addr7)
{
    if ((p_dev == 0) || (p_bus == 0)) {
        return PORT_ERR_PARAM;
    }
    p_dev->bus_ptr = p_bus;
    p_dev->addr7 = addr7;
    p_dev->is_ready = 1U;
    return PORT_OK;
}

port_status_t drv_sht30_read(struct drv_sht30 *p_dev, float *p_temp, float *p_humi)
{
    if ((p_dev == 0) || (p_dev->is_ready == 0U)) {
        return PORT_ERR_NOT_READY;
    }
    /* 只调 port_i2c_* / port_delay_*，不出现 HAL/GPIO_PIN_ */
    (void)s_cmd_read;
    return PORT_OK;
}
```

```c
/* App/app_tem_hum.c：实例对象由 App 持有 */
#include "drv_sht30.h"
#include "port_i2c.h"

static struct drv_sht30 s_sht30;   /* 句柄，状态在对象里 */

port_status_t app_tem_hum_init(struct port_i2c *p_bus)
{
    return drv_sht30_init(&s_sht30, p_bus, 0x44U);
}
```

**硬规则**：

- Driver `.c` 只允许 `static const` 常量/ops 表；**不要 `static struct xxx` 实例状态**
- 多实例：`static struct drv_sht30 s_a, s_b;` 或实例数组，由 App/Port 持有
- 引脚只在 `Port/port_pin_map.h`；Driver 不引用
- Driver 不 include `stm32f1xx_hal.h`、`GPIO_TypeDef`、`HAL_*`
- Driver 通过 `port_i2c_*` / `port_spi_*` / `port_gpio_*` / `port_delay_*` 访问硬件
- 单实例特例（板载 LED/按键/蜂鸣器）可直接放 `Port`，不必套 Driver

## 四、什么时候用 ops 表

| 场景 | 做法 | 例子 |
| --- | --- | --- |
| 单一实现、编译期确定 | 直接调用 | 板载 LED、按键、蜂鸣器 |
| 多类型/多实现，运行期并存 | `ops + void *ctx` | 多型号传感器、存储、总线 |
| 跨平台可移植 | 接口头 + 每平台一份实现，链接期选择 | 不同板型的 Port |
| 需要桩测试 | 接口 + 注入 | 协议层注入存储 ops |

- 不要给 LED/按键默认套 ops；单实现直接调用零开销
- `void *ctx` 会丢编译期检查；多类型时用宏 `SENSOR_DEV(name, ops, ctx)` 收口
- 多实例同类型优先“句柄 + 直接方法”，不必强行 ops

## 五、旧模式（仅兼容）

旧 skill 的“Driver 接口 `drv_<dev>.h` + Port 实现 `port_<dev>.c`”只适用于：

- 已有工程已经这样写
- 想保持接口/实现物理分离且 Port 只做适配

新项目默认按本文：**Port 做板级，Driver 做板外芯片**。旧 `Port/port_display.c`（TM1637）应迁到 `Driver/tm1637/drv_tm1637.c`；板载按键/蜂鸣器留在 Port。

## 六、换芯片/换板怎么改

- 换板：只改 `Port/`（引脚、时钟、MSP、总线）；Driver/App 不动
- 换同类型芯片（SHT30→SHT31）：改 `Driver/sht30` → `Driver/sht31` + App 服务；Port 不动
- 换芯片接口（I2C→SPI）：改 Driver 内部总线调用 + Port 总线；App 接口不变

## 七、自检

- [ ] `Port` 只放板级：引脚/时钟/MSP/总线/片内 Flash/板载小件
- [ ] `Driver` 放板外芯片；不 include HAL/`port_pin_map.h`
- [ ] 驱动 `.c` 没有 `static struct` 实例状态（常量表除外）
- [ ] 多实例对象由 App/Port 持有
- [ ] 单一实现没有强套 ops
- [ ] App 不引用引脚；Port 不写芯片协议
- [ ] 边界扫描：`rg "HAL_|GPIO_PIN_|GPIO_TypeDef|huart" App Driver Common Middleware` 为空（Port/ThirdParty 适配层除外）
