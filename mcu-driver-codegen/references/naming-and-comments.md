# 命名与注释规范（按图1执行，结构体不用 typedef）

## 一、总基调

- 全小写 + 下划线分隔（snake_case），配合**作用域/类型前缀**
- `_t` **只用于 typedef 的类型名**，绝不用于变量名
- **结构体不用 typedef 取别名**，直接写 `struct xxx`
- 所有变量、结构体成员都要有**行尾注释**说明作用
- 引脚别名必须是 `<名>_GPIO_PORT` / `<名>_GPIO_PIN` 两个宏；Port GPIO 接口用 `(GPIO_TypeDef *p_port, uint16_t pin)`；**禁止 `bsp_gpio_t` 结构体**

## 二、变量与指针

| 类别 | 推荐格式 | 示例 |
| --- | --- | --- |
| 全局指针 | `g_p_` + 描述 | `uint8_t *g_p_adc_buffer;  /* ADC 采样缓冲区指针 */` |
| 静态指针 | `s_p_` + 描述 | `static uart_t *s_p_uart_handle;  /* 串口句柄，仅本文件可见 */` |
| 局部指针 | `p_` + 描述 | `uint8_t *p_data;  /* 待发送数据指针 */` |
| 结构体成员指针 | 描述 + `_ptr` 后缀 | `uint8_t *rx_buf_ptr;  /* 接收缓冲区指针 */` |
| 宏定义 | 全大写 + 下划线 | `#define BMS_MAX_VOLTAGE 4200` |
| 全局变量 | `g_` + 小写下划线 | `uint32_t g_sys_tick_ms;  /* 系统毫秒计数，SysTick 递增 */` |
| 静态变量 | `s_` + 小写下划线 | `static uint8_t s_adc_buf[64];  /* ADC 采样缓存 */` |
| 局部变量 | 小写下划线，不加前缀，尽量简短 | `ret`、`len`、`i`、`timeout_ms` |
| 结构体成员 | 小写下划线，不加前缀，必须带语义后缀 | `voltage_mv`、`timeout_ms`、`is_ready`、`rx_buf` |

**指针规则**：
- 全局指针 = `g_p_`，静态指针 = `s_p_`，局部指针 = `p_`
- 结构体成员指针用 `_ptr` 后缀（`rx_buf_ptr`、`next_node_ptr`）
- 数组不按指针命名（`s_adc_buf[64]`，不是 `s_p_adc_buf`）
- 双重指针：`g_p_p_xxx`（少用，能不用就不用）

**静态全局变量**：仍然用 `s_` 前缀（作用域是文件，不是函数）。
**RTOS 句柄**：`QueueHandle_t g_sensor_queue;`（按全局变量 `g_` 规则，`Handle_t` 本身是指针包装，不额外加 `p_`）。

## 三、类型：结构体不用 typedef

**结构体**定义成 `struct <模块>_<对象>`，使用时不写 typedef：

```c
struct bms_info {
    uint16_t cell_count;      /* 电芯数量 */
    uint32_t voltage_mv;      /* 总电压，单位 mV */
    uint8_t  is_ready;        /* 1=数据有效 */
};

struct bms_info g_bms_info;   /* 全局 BMS 信息 */
```

- 定义：`struct <模块>_<对象> { ... };`
- 声明变量：`struct bms_info g_bms_info;`
- 函数参数：`const struct bms_info *p_info`
- **禁止**：`typedef struct { ... } bms_info_t;`

**枚举**按图1的 typedef 规则：

```c
typedef enum {
    SYSTEM_MODE_AUTO = 0,     /* 自动模式 */
    SYSTEM_MODE_MANUAL        /* 手动模式 */
} system_mode_t;
```

- `_t` 只出现在类型名（`system_mode_t`），变量仍用 `snake_case`（`system_mode_t g_system_mode;`）

**其他 typedef 类型**：`<名>_t`，如 `typedef uint32_t bms_flags_t;`

## 四、函数

| 类别 | 规则 | 示例 |
| --- | --- | --- |
| 对外 API | `<模块>_<对象>_<动作>`（对象在动作前） | `bms_cell_voltage_get()`、`oled_screen_clear()`、`dht11_read()` |
| App 服务 API | `app_<对象>_<动作>` | `app_tem_get()`、`app_humi_get()`、`app_status_set_fault()` |
| 初始化 | `<模块>_init()`（对象可省略） | `dht11_init()`、`app_tem_hum_init()` |
| 静态函数 | `prv_<对象>_<动作>` | `prv_speed_get()`、`prv_wait_ready()` |
| 中断回调 | `<模块>_<事件>_callback` | `esp8266_rx_callback()` |

> 图1 特意强调：是"对象在前，动作在后"（`bms_cell_voltage_get`），不是 `get_cell_voltage`。

## 五、注释类型

1. **文件头（Doxygen）**
```c
/**
 * @file    dht11.c
 * @brief   DHT11 温湿度传感器驱动（Driver 层）
 * @author  <作者>
 * @date    2026-03-01
 * @version 1.0.0
 * @note    基于 STM32F103 HAL 库；通过 port_gpio/port_delay_us 访问硬件
 */
```

2. **函数（Doxygen）**
```c
/**
 * @brief  读取一次温湿度
 * @param  p_out 输出数据
 * @retval PORT_OK 成功；PORT_ERR_TIMEOUT 无响应
 * @note   两次读取间隔需 ≥1s
 */
port_status_t dht11_read(struct dht11_dev *p_self, struct dht11_data *p_out);
```

3. **结构体/枚举（@brief + 成员行尾）**
```c
/**
 * @brief DHT11 采样数据
 */
struct dht11_data {
    float temp_c;      /* 温度，单位℃ */
    float humi_pct;    /* 湿度，单位%RH */
    uint32_t tick_ms;  /* 采样时间戳，单位 ms */
};
```

4. **变量行注释（强制）**：每个全局/静态/局部变量都要解释作用
```c
static uint8_t s_is_ready = 0;    /* 1=器件初始化完成 */
static uint32_t s_last_read_ms;   /* 上次读取时刻，用于限制 1s 间隔 */
uint8_t ret;                      /* 函数返回值 */
```

5. **行内注释**：解释"为什么/边界"
```c
/* 等待 DHT11 拉低响应，典型 80us；超时说明器件未接 */
```

6. **分区**
```c
/* ==================== 私有函数 ==================== */
```

## 六、完整示例（Driver 层 C 面向对象）

> 注：下方是**合并模式**命名/注释示例，仅用于说明命名规则；新项目默认 Driver/Port 分离（`Driver/drv_<dev>.h` + `Port/port_<dev>.c`），见 `driver-patterns.md`。

```c
/* Driver/dht11/dht11.h（合并模式示例） */
#ifndef DHT11_H
#define DHT11_H

#include <stdint.h>
#include "port_common.h"
#include "port_pin_map.h"

/* 实例配置（static const，放 Flash） */
struct dht11_cfg {
    GPIO_TypeDef *data_port_ptr;   /* 数据脚端口，来自 Port */
    uint16_t data_pin;             /* 数据脚引脚，来自 Port */
    uint32_t timeout_ms;           /* 单次读取超时，单位 ms */
};

/* 采样数据 */
struct dht11_data {
    float temp_c;      /* 温度，单位℃ */
    float humi_pct;    /* 湿度，单位%RH */
    uint32_t tick_ms;  /* 采样时间戳，单位 ms */
};

/* 实例状态（放 RAM） */
struct dht11_state {
    uint8_t is_ready;        /* 1=初始化完成 */
    uint32_t last_read_ms;   /* 上次读取时刻 */
    uint16_t err_count;      /* 连续错误计数 */
};

struct dht11_dev;

/* 操作虚表（static const） */
struct dht11_ops {
    port_status_t (*init)(struct dht11_dev *p_self);
    port_status_t (*read)(struct dht11_dev *p_self, struct dht11_data *p_out);
};

/* 实例 */
struct dht11_dev {
    const struct dht11_ops *ops_ptr;   /* 虚表 */
    const struct dht11_cfg *cfg_ptr;   /* 配置 */
    struct dht11_state state;          /* 状态 */
};

port_status_t dht11_init(struct dht11_dev *p_self, const struct dht11_cfg *p_cfg);
port_status_t dht11_read(struct dht11_dev *p_self, struct dht11_data *p_out);

#endif /* DHT11_H */
```

```c
/* Driver/dht11/dht11.c */
static port_status_t prv_dht11_init(struct dht11_dev *p_self);
static port_status_t prv_dht11_read(struct dht11_dev *p_self, struct dht11_data *p_out);

static const struct dht11_ops s_dht11_ops = {
    .init = prv_dht11_init,
    .read = prv_dht11_read,
};

port_status_t dht11_init(struct dht11_dev *p_self, const struct dht11_cfg *p_cfg)
{
    if (p_self == 0 || p_cfg == 0) {
        return PORT_ERR_PARAM;
    }
    p_self->ops_ptr = &s_dht11_ops;
    p_self->cfg_ptr = p_cfg;
    p_self->state.is_ready = 0U;
    p_self->state.last_read_ms = 0U;
    p_self->state.err_count = 0U;
    return p_self->ops_ptr->init(p_self);
}

port_status_t dht11_read(struct dht11_dev *p_self, struct dht11_data *p_out)
{
    if (p_self == 0 || p_self->ops_ptr == 0 || p_self->cfg_ptr == 0) {
        return PORT_ERR_PARAM;
    }
    return p_self->ops_ptr->read(p_self, p_out);
}
```

## 七、生成后自检

- [ ] 全小写 + 下划线，无驼峰混用
- [ ] 全局/静态/局部/成员指针前缀正确（`g_p_`/`s_p_`/`p_`/`_ptr`）
- [ ] 结构体是 `struct xxx`，没有 `typedef struct`
- [ ] `_t` 只出现在类型名
- [ ] 对外函数是"模块_对象_动作"，静态函数是 `prv_...`
- [ ] 每个变量、成员都有行尾注释
- [ ] 注释语言统一，不中英混排
