# 驱动代码模式（骨架、错误码、超时、线程安全）

> 命名遵循：全小写 + 下划线；对外函数 `<模块>_<对象>_<动作>`；静态函数 `prv_...`；结构体 `struct xxx`（不 typedef）；变量行尾注释。

## 一、标准骨架

```c
/* bsp_xxx.c */
#include "bsp_xxx.h"
#include "bsp_pin_map.h"   /* 引脚宏 */
#include "bsp_config.h"    /* 板级参数 */

/* ==================== 模块内部状态 ==================== */
static struct xxx_state {
    uint8_t is_ready;        /* 1=初始化完成 */
    uint32_t last_read_ms;   /* 上次读取时刻 */
    uint16_t err_count;      /* 连续错误计数 */
} s_xxx_state;               /* 模块状态实例，仅本文件可见 */

/* ==================== 私有函数 ==================== */
static bsp_status_t prv_wait_ready(uint32_t timeout_ms);

/* ==================== 对外接口 ==================== */
bsp_status_t xxx_init(void)
{
    /* 1. 引脚/总线初始化（宏来自 bsp_pin_map.h / bsp_config.h）
       2. 上电延时
       3. 读 ID / 自检
       4. 置就绪标志 */
    s_xxx_state.is_ready = 1;
    return BSP_OK;
}

bsp_status_t xxx_data_read(struct xxx_data *p_out)
{
    if (p_out == 0 || s_xxx_state.is_ready == 0) {
        return BSP_ERR_PARAM;
    }
    /* 读寄存器/时序；超时返回 BSP_ERR_TIMEOUT；CRC 错返回 BSP_ERR_CRC */
    return BSP_OK;
}
```

## 二、统一错误码

```c
typedef enum {
    BSP_OK = 0,          /* 成功 */
    BSP_ERR_PARAM,       /* 参数错误 */
    BSP_ERR_TIMEOUT,     /* 超时 */
    BSP_ERR_IO,          /* 总线/IO 错误 */
    BSP_ERR_NOT_READY,   /* 未初始化 */
    BSP_ERR_CRC,         /* 校验失败 */
    BSP_ERR_BUSY         /* 总线忙 */
} bsp_status_t;
```

规则：
- 所有对外函数返回 `bsp_status_t`（纯设置类可返回 void）
- 不返回裸 `0/-1`，调用方不用猜
- 错误码放 `BSP/bsp_common.h`

## 三、超时与重试

- 所有"等待"都要有超时（循环计数或 `HAL_GetTick()` 差值）
- 重试只用于瞬时错误（总线忙、ACK 失败），不用于参数错误
- 超时时间进 `BSP/bsp_config.h`（如 `DHT11_TIMEOUT_MS`）

```c
static bsp_status_t xxx_wait_flag(uint32_t timeout_ms)
{
    uint32_t start_ms = HAL_GetTick();   /* 超时计时起点 */

    while (!xxx_flag_is_set()) {
        if (HAL_GetTick() - start_ms > timeout_ms) {
            return BSP_ERR_TIMEOUT;
        }
    }
    return BSP_OK;
}
```

## 四、总线访问与线程安全

```c
/* BSP 层提供，裸机下为空实现，RTOS 下用互斥 */
bsp_status_t bsp_i2c_lock(uint32_t timeout_ms);
void         bsp_i2c_unlock(void);
```

- 同一 I2C/SPI 上挂多个器件时，**每次传输**加锁，不要整段业务加锁
- 锁的粒度尽量小；不要在锁内做长延时
- 裸机下空实现，保证代码一份、两种运行方式都能用

## 五、ISR 与主循环边界

| 放中断里 | 放任务/主循环 |
| --- | --- |
| 读数据寄存器、清标志 | 协议解析、控制计算 |
| 存一字节到环形缓冲 | 显示刷新 |
| 发信号量/队列（FromISR） | 串口打印 |
| 计脉冲/测周期 | 重试与错误恢复 |

共享变量示例：

```c
static volatile uint8_t s_rx_byte;   /* ISR 写入、主循环读取，单字节原子 */
```

```c
static volatile uint32_t s_pulse_width_us;  /* ISR 写、主循环读；32 位对齐读写原子 */
```

## 六、时序敏感器件（DHT11/DS18B20/超声波）

- 必须提供 us 级延时：`bsp_delay_us(us)`
- 临界区内关中断（短），读完立即开
- 采样间隔写进宏（DHT11 ≥1s）
- 驱动内不用 `vTaskDelay` 做位时序
- 校验失败重试 1～2 次，连续失败置故障

## 七、非阻塞设计

**裸机**：状态机

```c
typedef enum {
    XXX_STATE_IDLE = 0,   /* 空闲 */
    XXX_STATE_WAIT,       /* 等待转换完成 */
    XXX_STATE_DONE        /* 转换完成 */
} xxx_state_t;

static xxx_state_t s_xxx_state = XXX_STATE_IDLE;   /* 当前状态 */

void xxx_poll(void)   /* 主循环调用，不阻塞 */
{
    switch (s_xxx_state) {
        case XXX_STATE_IDLE:  xxx_start(); s_xxx_state = XXX_STATE_WAIT; break;
        case XXX_STATE_WAIT:  if (xxx_is_ready()) s_xxx_state = XXX_STATE_DONE; break;
        default: break;
    }
}
```

**RTOS**：任务里阻塞等待队列/信号量，驱动本身不长时间阻塞。

## 八、日志与调试

```c
#define BSP_LOG(fmt, ...)  bsp_usart_printf("[BSP] " fmt "\r\n", ##__VA_ARGS__)
```

- 调试日志可开关（`BSP_LOG_EN`）
- RTOS 下日志加互斥或使用专用低优先级任务，避免多任务交错
- 不在中断里打印

## 九、配置分层（引脚只在 BSP）

`BSP/bsp_pin_map.h`：

```c
/* 引脚（与硬件搭建文档一致） */
#define DHT11_DATA_PORT        GPIOA      /* DHT11 数据端口 */
#define DHT11_DATA_PIN         GPIO_PIN_11 /* DHT11 数据引脚 */
#define OLED_SCL_PORT          GPIOB      /* OLED SCL 端口 */
#define OLED_SCL_PIN           GPIO_PIN_6 /* OLED SCL 引脚 */
#define OLED_SDA_PORT          GPIOB      /* OLED SDA 端口 */
#define OLED_SDA_PIN           GPIO_PIN_7 /* OLED SDA 引脚 */
```

`BSP/bsp_config.h`：

```c
/* 板级参数 */
#define DHT11_TIMEOUT_MS       10         /* 单次读取超时，单位 ms */
#define I2C_TIMEOUT_MS         20         /* 总线锁超时，单位 ms */
```

`App/app_config.h`（只放业务参数）：

```c
#define DHT11_SAMPLE_PERIOD_MS 1000       /* 业务采样周期，单位 ms */
#define TEMP_TARGET_C          30.0f      /* 目标温度，单位℃ */
```

> App 层不 include `bsp_pin_map.h`；引脚只由 BSP 使用。

## 十、自检

- [ ] 所有等待都有超时
- [ ] 对外函数有参数检查
- [ ] 错误码统一为 `bsp_status_t`
- [ ] 总线访问加锁（RTOS）
- [ ] ISR 不做重活
- [ ] 时序模块有 us 延时实现
- [ ] 引脚/参数来自配置宏
- [ ] 结构体 `struct xxx`，无 typedef
- [ ] 每个变量/成员有行尾注释
