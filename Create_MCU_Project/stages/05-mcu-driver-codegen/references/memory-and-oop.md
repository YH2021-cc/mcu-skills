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
- 只被一个模块使用，且该模块本身就是 Port/BSP 的板载小件

> 单实现/硬实时直接调用；不为"看起来有设计模式"而对象化。

**做法**：结构体 + 调用方句柄；多类型/多实现时才加 ops 表；全部 C 语言，不用 C++。

> 引脚别名必须拆成 `<名>_GPIO_PORT` / `<名>_GPIO_PIN` 两个宏；**禁止 `bsp_gpio_t` 结构体**；Port GPIO 接口参数是 `(GPIO_TypeDef *p_port, uint16_t pin)`。
> Port = BSP（板级）；Driver = 板外芯片；`Driver/<dev>/drv_<dev>.c/h` 不出现 `GPIO_TypeDef`/引脚宏/HAL；Driver 只调 Port 的 `port_i2c_*`/`port_spi_*`/`port_delay_*`（见 `driver-port-split.md`）。

```c
/* Driver/sht30/drv_sht30.h：句柄由 App/Port 持有 */
struct port_i2c;

struct sht30_data {
    float temp_c;      /* 温度，单位℃ */
    float humi_pct;    /* 湿度，单位%RH */
    uint32_t tick_ms;  /* 采样时间戳，单位 ms */
};

struct drv_sht30 {
    struct port_i2c *bus_ptr;   /* 总线对象 */
    uint8_t addr7;              /* 7 位地址 */
    uint8_t is_ready;           /* 1=初始化完成 */
};

port_status_t drv_sht30_init(struct drv_sht30 *p_dev, struct port_i2c *p_bus, uint8_t addr7);
port_status_t drv_sht30_read(struct drv_sht30 *p_dev, struct sht30_data *p_out);
```

```c
/* App/app_tem_hum.c：多实例由 App 静态持有 */
static struct drv_sht30 s_sht30_room;   /* 室内 */
static struct drv_sht30 s_sht30_out;    /* 室外 */

port_status_t app_tem_hum_init(struct port_i2c *p_bus)
{
    (void)drv_sht30_init(&s_sht30_room, p_bus, 0x44U);
    return drv_sht30_init(&s_sht30_out, p_bus, 0x45U);
}
```

- Driver 头不出现 `GPIO_TypeDef`/引脚；Driver `.c` 不写 `static struct` 实例状态
- 实例大小按 `sizeof(struct drv_sht30)` 计；多实例由 App/Port 静态对象持有
- App 只 include `drv_sht30.h` 和 Port 总线头（初始化用）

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
