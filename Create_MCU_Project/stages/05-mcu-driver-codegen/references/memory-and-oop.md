# 内存预估与 C 面向对象

## 一、为什么要先估内存

写代码前先算 Flash/RAM，决定：

- 能否上 RTOS / GUI
- 器件驱动用"面向对象多实例"还是"单实例简化"
- 缓冲区、栈、堆留多少
- 是否需要换更大 RAM 的型号

**先估后写**，不要写完再发现 RAM 不够。

## 二、F103C8T6 预算基线

| 资源 | 容量 | 建议占用上限 | 说明 |
| --- | --- | --- | --- |
| Flash | 64KB | ≤ 80%（约 51KB） | 字库、协议栈、LVGL 很吃 Flash |
| RAM | 20KB | ≤ 70%（约 14KB） | 栈、堆、缓冲、LVGL 显存 |
| 主栈 | 1KB 起 | — | 裸机中断嵌套/局部变量 |
| 任务栈 | 256～1024 word/任务 | — | RTOS 时 |
| FreeRTOS 堆 | 8～16KB | — | 用静态创建可省 |
| LVGL 显存 | 屏 1/10 起 | — | 20KB RAM 上要精打细算 |

## 三、内存预估表（写进 `Docs/memory-budget.md`）

| 项 | 估算 | 说明 |
| --- | --- | --- |
| 代码（.text） | [ ]KB | 驱动 + 协议 + 中间件 |
| 常量/字库/图片 | [ ]KB | Flash |
| 全局/静态变量 | [ ]B | 含驱动实例 |
| 驱动实例 | N × sizeof(dev) | 每个器件每实例 |
| 缓冲区 | [ ]B | 串口/I2C/ADC/显示 |
| 主栈 | [ ]B | 裸机 |
| 任务栈 | 任务数 × [ ]B | RTOS |
| 堆 | [ ]B | 尽量 0；必须时固定池 |
| **合计 RAM** | **[ ]B / 20KB** | 目标 ≤70% |
| **合计 Flash** | **[ ]KB / 64KB** | 目标 ≤80% |

> 余量 <30%（RAM）或 <20%（Flash）时，先砍功能或换型号，不要硬塞。

## 四、什么时候用 C 面向对象

**前提**：内存估算通过，RAM 有余量，**且**满足以下至少一条：

- 同类外设多实例（多路 LED/串口/传感器）
- 实现可能替换（换板、换芯片、换驱动方式）
- 需要桩测试/仿真
- 被多个模块/多个项目复用

**不需要 OOP 的情况**：

- 全工程只有一种实现，且可预见永不替换
- 硬实时最短路径，多一层间接不可接受
- 只被一个模块使用，且该模块本身就是 Port

> 单实现/硬实时直接写 Port 函数；不为"看起来有设计模式"而对象化。

**做法**：结构体 + 函数指针虚表 + 实例，全部 C 语言，不用 C++。

> 引脚别名必须拆成 `<名>_GPIO_PORT` / `<名>_GPIO_PIN` 两个宏；**禁止 `bsp_gpio_t` 结构体**；Port GPIO 接口参数是 `(GPIO_TypeDef *p_port, uint16_t pin)`。
> 分离模式下，`drv_<dev>.h` 不出现 `GPIO_TypeDef`/引脚宏/HAL；这些只放 `Port/port_<dev>.c`（见 `driver-port-split.md`）。

```c
/* Driver/dht11/drv_dht11.h：只描述能力，不含引脚/HAL */
struct dht11_data {
    float temp_c;       /* 温度，单位℃ */
    float humi_pct;     /* 湿度，单位%RH */
    uint32_t tick_ms;   /* 采样时间戳，单位 ms */
};

struct drv_dht11;

struct drv_dht11_ops {
    port_status_t (*init)(struct drv_dht11 *p_self);
    port_status_t (*read)(struct drv_dht11 *p_self, struct dht11_data *p_out);
};

struct drv_dht11 {
    const struct drv_dht11_ops *ops_ptr;   /* 虚表 */
};
```

```c
/* Port/port_dht11.c：引脚/状态/工厂都在 Port */
struct port_dht11 {
    struct drv_dht11 base;          /* 必须是首成员 */
    GPIO_TypeDef *data_port_ptr;    /* 数据脚端口 */
    uint16_t data_pin;              /* 数据脚引脚 */
    uint32_t timeout_ms;            /* 超时 */
    struct dht11_data last;         /* 最近一次采样 */
    uint8_t is_ready;               /* 1=初始化完成 */
};

static struct port_dht11 s_dht11_room;   /* 室内，静态实例 */
static struct port_dht11 s_dht11_out;    /* 室外 */

static const struct drv_dht11_ops s_dht11_ops = {
    .init = prv_dht11_init,
    .read = prv_dht11_read,
};

struct drv_dht11 *port_dht11_create_room(void)
{
    s_dht11_room.base.ops_ptr = &s_dht11_ops;
    s_dht11_room.data_port_ptr = DHT11_ROOM_GPIO_PORT;
    s_dht11_room.data_pin = DHT11_ROOM_GPIO_PIN;
    s_dht11_room.timeout_ms = 10U;
    return &s_dht11_room.base;
}
```

- Driver 头不出现 `GPIO_TypeDef`/引脚；实例大小按 `sizeof(struct port_dht11)` 计
- 多实例：Port 内静态实例数组，工厂返回 `struct drv_dht11 *`
- App 只 include `drv_dht11.h`

### 内存紧张时

- 用单实例 + 普通函数（`dht11_init()`/`dht11_read()`），省略 ops 指针
- 或编译期裁剪：只保留实际用到的器件与实例
- 仍然不允许 C++、不允许 malloc

## 五、动态内存规则

| 运行方式 | 规则 |
| --- | --- |
| 裸机 | **禁止** `malloc/free/calloc/realloc`；全部静态分配 |
| RTOS | 优先静态创建（`xTaskCreateStatic`、静态队列）；堆只允许固定大小并在文档说明 |
| 任何情况 | 不用标准库 malloc；需要动态时用固定内存池，并写清上限 |

## 六、硬件延时（禁止软件延时）

- **禁止**空循环校准：`for(i=0;i<n;i++);`、`__NOP()` 循环、`while(delay--);`
- `port_delay_us()` 必须基于 **DWT / TIM / SysTick** 等硬件计数
- `port_delay_ms()` 用 `HAL_Delay`、SysTick 或同一硬件定时器
- RTOS 任务里的"毫秒级等待"用 `vTaskDelay`；器件位时序仍用 `port_delay_us()`
- 交付时说明用了哪种硬件延时、时钟源、精度

模板见 `assets/port_delay_dwt.c` / `assets/port_delay_dwt.h`。

## 七、自检

- [ ] 写代码前有 `Docs/memory-budget.md`，RAM ≤70%、Flash ≤80%
- [ ] 器件驱动采用 C 面向对象（内存足够时）
- [ ] 多实例通过 `dev/cfg/state` 分离，无全局单例冲突
- [ ] 裸机无 malloc；RTOS 静态优先
- [ ] `port_delay_us` 基于 DWT/TIM/SysTick，无软件延时
- [ ] 实例/缓冲大小有依据
