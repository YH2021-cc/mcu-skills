# 器件驱动模式（Components 层，C 面向对象）

> 器件驱动放 `Components/<器件>/`；用 C 结构体 + 函数指针实现"对象"，不依赖 C++。
> 硬件访问只通过 BSP；延时必须用硬件延时（DWT/TIM/SysTick），禁止软件空循环。
> **引脚别名必须拆成 `<名>_GPIO_PORT` / `<名>_GPIO_PIN` 两个宏；禁止 `bsp_gpio_t` 结构体；BSP GPIO 接口参数是 `(GPIO_TypeDef *p_port, uint16_t pin)`。**
> 本节是**合并模式**（Driver+Port 合一，cfg 带 port/pin）；多板/多实现/需桩测试时用**分离模式**（见 `driver-port-split.md`：`drv_<dev>.h` 不碰 HAL/引脚 + `BSP/port_<dev>.c`）。

## 一、标准骨架（实例 + 虚表 + 配置 + 状态）

```c
/* Components/dht11/dht11.h */
struct dht11_cfg {
    GPIO_TypeDef *data_port_ptr;   /* 数据脚端口，来自 BSP/bsp_pin_map.h */
    uint16_t data_pin;             /* 数据脚引脚，来自 BSP/bsp_pin_map.h */
    uint32_t timeout_ms;           /* 单次等待超时，单位 ms */
};

struct dht11_data {
    float temp_c;       /* 温度，单位℃ */
    float humi_pct;     /* 湿度，单位%RH */
    uint32_t tick_ms;   /* 采样时间戳，单位 ms */
};

struct dht11_state {
    uint8_t is_ready;        /* 1=初始化完成 */
    uint32_t last_read_ms;   /* 上次读取时刻 */
    uint16_t err_count;      /* 连续错误计数 */
};

struct dht11_dev;

struct dht11_ops {
    bsp_status_t (*init)(struct dht11_dev *p_self);
    bsp_status_t (*read)(struct dht11_dev *p_self, struct dht11_data *p_out);
};

struct dht11_dev {
    const struct dht11_ops *ops_ptr;   /* 虚表 */
    const struct dht11_cfg *cfg_ptr;   /* 配置 */
    struct dht11_state state;          /* 状态 */
};

bsp_status_t dht11_init(struct dht11_dev *p_self, const struct dht11_cfg *p_cfg);
bsp_status_t dht11_read(struct dht11_dev *p_self, struct dht11_data *p_out);
```

```c
/* Components/dht11/dht11.c */
static bsp_status_t prv_dht11_init(struct dht11_dev *p_self);
static bsp_status_t prv_dht11_read(struct dht11_dev *p_self, struct dht11_data *p_out);

static const struct dht11_ops s_dht11_ops = {
    .init = prv_dht11_init,
    .read = prv_dht11_read,
};

bsp_status_t dht11_init(struct dht11_dev *p_self, const struct dht11_cfg *p_cfg)
{
    if (p_self == 0 || p_cfg == 0) {
        return BSP_ERR_PARAM;
    }
    p_self->ops_ptr = &s_dht11_ops;
    p_self->cfg_ptr = p_cfg;
    p_self->state.is_ready = 0U;
    p_self->state.last_read_ms = 0U;
    p_self->state.err_count = 0U;
    return p_self->ops_ptr->init(p_self);
}

bsp_status_t dht11_read(struct dht11_dev *p_self, struct dht11_data *p_out)
{
    if (p_self == 0 || p_self->ops_ptr == 0 || p_self->cfg_ptr == 0) {
        return BSP_ERR_PARAM;
    }
    return p_self->ops_ptr->read(p_self, p_out);
}
```

## 二、多实例

```c
static struct dht11_dev s_dht11_room;   /* 室内实例 */
static struct dht11_dev s_dht11_out;    /* 室外实例 */

static const struct dht11_cfg s_cfg_room = {
    .data_port_ptr = DHT11_ROOM_GPIO_PORT,
    .data_pin = DHT11_ROOM_GPIO_PIN,
    .timeout_ms = 10U,
};
static const struct dht11_cfg s_cfg_out = {
    .data_port_ptr = DHT11_OUT_GPIO_PORT,
    .data_pin = DHT11_OUT_GPIO_PIN,
    .timeout_ms = 10U,
};

dht11_init(&s_dht11_room, &s_cfg_room);
dht11_init(&s_dht11_out, &s_cfg_out);
```

- 同一器件多个实例：配置不同（引脚/地址/超时），代码共用
- 每个实例状态独立，不共用全局变量
- 内存不足时降级为单实例，但接口仍保留 `p_self`

## 三、硬件延时（硬性要求）

| 用途 | 实现 |
| --- | --- |
| us 级位时序 | `bsp_delay_us()`，基于 DWT/TIM/SysTick |
| ms 级等待 | `bsp_delay_ms()`（HAL_Delay/SysTick）或 RTOS `vTaskDelay` |
| 禁止 | `for(i=0;i<n;i++);`、`while(delay--);`、`__NOP()` 校准循环 |

模板见 `assets/bsp_delay_dwt.c` / `assets/bsp_delay_dwt.h`。

## 四、总线与 GPIO 访问

- 器件驱动通过 BSP 接口：`bsp_i2c_*` / `bsp_spi_*` / `bsp_gpio_*` / `bsp_delay_*`
- 不直接写寄存器，不直接操作 `GPIOx->ODR`
- 共享 I2C/SPI 总线：每次传输调用 `bsp_i2c_lock/unlock`（RTOS 下 App 注入互斥）
- 同一器件多实例共用总线时，锁的粒度是"一次传输"，不是整个业务

## 五、错误码与超时

```c
typedef enum {
    BSP_OK = 0,          /* 成功 */
    BSP_ERR_PARAM,       /* 参数错误 */
    BSP_ERR_TIMEOUT,     /* 超时 */
    BSP_ERR_IO,          /* 总线/IO 错误 */
    BSP_ERR_NOT_READY,   /* 未初始化 */
    BSP_ERR_CRC          /* 校验失败 */
} bsp_status_t;
```

- 所有等待有超时，不无限等
- 重试只用于瞬时错误（ACK 失败/总线忙）
- 超时时间进 `BSP/bsp_config.h` 或实例 `cfg`
- 连续错误累加，超阈值置故障

## 六、ISR 与主循环边界

| 放中断里 | 放任务/主循环 |
| --- | --- |
| 读数据寄存器、清标志 | 协议解析、控制计算 |
| 存一字节到环形缓冲 | 显示刷新 |
| 发信号量/队列（FromISR） | 串口打印 |
| 计脉冲/测周期 | 重试与错误恢复 |

## 七、非阻塞设计

**裸机**：`xxx_poll()` 状态机，不用长阻塞。

**RTOS**：任务阻塞在队列/信号量上，驱动函数不长时间阻塞；位时序用硬件延时。

## 八、内存与动态分配

- 实例、配置、状态、缓冲区全部**静态分配**
- 裸机：**禁止** `malloc/free/calloc/realloc`
- RTOS：优先静态创建（`xTaskCreateStatic`、静态队列）；堆仅固定大小并写入内存预算
- 实例大小进 `Docs/memory-budget.md`：`N × sizeof(struct xxx_dev)`

## 九、配置分层

| 配置 | 放哪 |
| --- | --- |
| 引脚别名 | `BSP/bsp_pin_map.h`（如 `DHT11_ROOM_GPIO_PORT` + `DHT11_ROOM_GPIO_PIN`） |
| 总线/超时默认值 | `BSP/bsp_config.h` |
| 实例配置（合并） | App 服务里的 `static const struct xxx_cfg` |
| 实例配置（分离） | `BSP/port_<dev>.c` 的静态实例/创建参数；`drv_<dev>.h` 不出现引脚 |
| 业务参数 | `App/app_config.h` |

## 十、合并模式 vs 分离模式

| | 合并模式 | 分离模式 |
| --- | --- | --- |
| 文件 | `Components/<dev>/<dev>.c/h` | `Components/<dev>/drv_<dev>.h` + `BSP/port_<dev>.c` |
| 驱动头 | 可含 `GPIO_TypeDef`/pin（cfg） | **禁止** HAL/GPIO/引脚 |
| 适用 | 单板、单实现、小项目 | 多板、多实现、复用、桩测试 |
| 换板 | 改 cfg/Port | 只换 Port |

分离模式的最小骨架：

```c
/* drv_led.h：只描述能力 */
struct drv_led;
struct drv_led_ops { void (*on)(struct drv_led *p_self); void (*off)(struct drv_led *p_self); };
struct drv_led { const struct drv_led_ops *ops_ptr; };
void drv_led_on(struct drv_led *p_self);
```

```c
/* port_led.c：才碰 GPIO/HAL */
struct port_led { struct drv_led base; GPIO_TypeDef *port_ptr; uint16_t pin; uint8_t active_level; };
static struct port_led s_port_led;   /* 静态实例 */
static const struct drv_led_ops s_ops = { .on = prv_on, .off = prv_off };
struct drv_led *port_led_create(GPIO_TypeDef *p_port, uint16_t pin, uint8_t active_level);
```

- App 只 include `drv_led.h`
- 工厂用静态实例，不 malloc
- 换板只改 `port_led.c`，App 不动

## 十一、自检

- [ ] 已选合并/分离模式，并写进约定书
- [ ] 分离模式 `drv_<dev>.h` 无 `GPIO_TypeDef`/引脚宏/`HAL_*`
- [ ] 器件驱动在 `Components/<器件>/`，不在 BSP
- [ ] 使用 dev/ops/cfg/state，可多实例
- [ ] 引脚用 `<名>_GPIO_PORT` / `<名>_GPIO_PIN` 两个别名，没有 `bsp_gpio_t`
- [ ] 硬件访问只通过 BSP，无直接寄存器
- [ ] 位时序用 `bsp_delay_us()`，无软件空循环
- [ ] 所有等待有超时
- [ ] 裸机无 malloc；RTOS 静态优先
- [ ] 实例大小已计入内存预算
- [ ] 模块边界四条自检通过
- [ ] 注释/命名符合规范
