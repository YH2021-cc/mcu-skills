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

> 引脚别名必须拆成 `<名>_GPIO_PORT` / `<名>_GPIO_PIN` 两个宏；**禁止 `bsp_gpio_t` 结构体**；BSP GPIO 接口参数是 `(GPIO_TypeDef *p_port, uint16_t pin)`。
> 分离模式下，`drv_<dev>.h` 不出现 `GPIO_TypeDef`/引脚宏/HAL；这些只放 `BSP/port_<dev>.c`（见 `driver-port-split.md`）。

```c
/* 配置（通常 static const，放 Flash） */
struct dht11_cfg {
    GPIO_TypeDef *data_port_ptr;   /* 数据脚端口，来自 BSP */
    uint16_t data_pin;             /* 数据脚引脚，来自 BSP */
    uint32_t timeout_ms;           /* 超时，单位 ms */
};

/* 实例状态（放 RAM） */
struct dht11_state {
    uint8_t is_ready;       /* 1=初始化完成 */
    uint32_t last_read_ms;  /* 上次读取时刻 */
    uint16_t err_count;     /* 连续错误计数 */
};

struct dht11_dev;

/* 虚表（static const，放 Flash） */
struct dht11_ops {
    bsp_status_t (*init)(struct dht11_dev *p_self);
    bsp_status_t (*read)(struct dht11_dev *p_self, struct dht11_data *p_out);
};

/* 实例（放 RAM） */
struct dht11_dev {
    const struct dht11_ops *ops;    /* 虚表 */
    const struct dht11_cfg *cfg;    /* 配置 */
    struct dht11_state state;       /* 状态 */
};

bsp_status_t dht11_init(struct dht11_dev *p_self, const struct dht11_cfg *cfg);
bsp_status_t dht11_read(struct dht11_dev *p_self, struct dht11_data *p_out);
```

### 多实例

```c
static struct dht11_dev s_dht11_room;   /* 室内 */
static struct dht11_dev s_dht11_out;    /* 室外 */

static const struct dht11_cfg s_cfg_room = {
    .data_port_ptr = DHT11_ROOM_GPIO_PORT,
    .data_pin = DHT11_ROOM_GPIO_PIN,
    .timeout_ms = 10,
};
static const struct dht11_cfg s_cfg_out = {
    .data_port_ptr = DHT11_OUT_GPIO_PORT,
    .data_pin = DHT11_OUT_GPIO_PIN,
    .timeout_ms = 10,
};

dht11_init(&s_dht11_room, &s_cfg_room);
dht11_init(&s_dht11_out, &s_cfg_out);
```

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
- `bsp_delay_us()` 必须基于 **DWT / TIM / SysTick** 等硬件计数
- `bsp_delay_ms()` 用 `HAL_Delay`、SysTick 或同一硬件定时器
- RTOS 任务里的"毫秒级等待"用 `vTaskDelay`；器件位时序仍用 `bsp_delay_us()`
- 交付时说明用了哪种硬件延时、时钟源、精度

模板见 `assets/bsp_delay_dwt.c` / `assets/bsp_delay_dwt.h`。

## 七、自检

- [ ] 写代码前有 `Docs/memory-budget.md`，RAM ≤70%、Flash ≤80%
- [ ] 器件驱动采用 C 面向对象（内存足够时）
- [ ] 多实例通过 `dev/cfg/state` 分离，无全局单例冲突
- [ ] 裸机无 malloc；RTOS 静态优先
- [ ] `bsp_delay_us` 基于 DWT/TIM/SysTick，无软件延时
- [ ] 实例/缓冲大小有依据
