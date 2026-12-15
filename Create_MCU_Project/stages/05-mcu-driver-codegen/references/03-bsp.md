# BSP 层规范

> BSP（Board Support Package）封装 **MCU 片上资源和板级资源**。
> 回答“这块板子上有什么、接在哪、时钟/中断/DMA/总线怎么用”，不写设备语义、不写业务逻辑。
> 接口模板：`assets/bsp_*_template.h`；引脚映射模板：`assets/bsp_pin_map_template.h`。

## 1. BSP 能做什么

| 能力 | 典型文件 | 说明 |
| --- | --- | --- |
| GPIO | `bsp/bsp_gpio.c/h` | 方向、上下拉、读写、外部中断配置 |
| UART | `bsp/bsp_uart.c/h` | 多个 UART 统一 ID 管理，支持 DMA/空闲中断 |
| SPI | `bsp/bsp_spi.c/h` | 多个 SPI，主从、时钟、片选、DMA |
| I2C | `bsp/bsp_i2c.c/h` | 多个 I2C；硬件或软件 I2C |
| ADC | `bsp/bsp_adc.c/h` | 多通道/多实例，采样、转换、DMA |
| PWM | `bsp/bsp_pwm.c/h` | 多定时器/多通道，频率/占空比 |
| 定时器 | `bsp/bsp_tim.c/h` | 定时中断、计数、输入捕获 |
| 外部中断 | `bsp/bsp_exti.c/h` | 引脚中断、回调、优先级 |
| DMA | `bsp/bsp_dma.c/h` | 多通道分配、启动/停止、剩余计数、回调 |
| 时钟树 | `bsp/bsp_clock.c/h` | 系统时钟、外设时钟、分频 |
| NVIC/中断 | `bsp/bsp_irq.c/h` | 中断优先级、使能/禁止、向量分发 |
| 片内 Flash | `bsp/bsp_flash.c/h` | 擦除/编程/读取/保护 |
| 板级初始化 | `bsp/board/board.c/h` | 时钟→GPIO→DMA→总线→板级小件 |
| 引脚映射 | `bsp/board/bsp_pin_map.h` | 引脚别名/引脚 ID → 实际引脚 |
| 板级配置 | `bsp/board/bsp_config.h` | 波特率、DMA 通道、中断优先级、实例数量 |
| 板载 LED/按键/蜂鸣器 | `bsp/bsp_led.c/h` 等 | 板子固有，不是板外芯片 |

## 2. 不该放在 BSP

- DHT11/SHT30/W25Q64/OLED/ESP8266 等板外芯片协议 → `drivers/`
- 业务状态机、控制策略、协议解析 → `app/`
- 软定时器、CRC、事件总线、日志、协议栈胶水 → `middleware/`
- 界面 → `ui/`
- 第三方库源码 → `third_party/`

## 3. 多实例统一管理（重点）

统一管理不是“每个实例一个 BSP 文件”，而是“**一套 API + ID 枚举 + 内部映射表**”。

### 3.1 UART 示例（与文档一致）

```c
/* bsp/bsp_uart.h */
typedef enum {
    BSP_UART_DEBUG = 0,
    BSP_UART_MODULE,
    BSP_UART_RS485,
    BSP_UART_COUNT
} bsp_uart_id_t;

typedef struct {
    uint32_t baudrate;
    uint8_t  tx_dma_id;     /* 0xFF = 不使用 DMA */
    uint8_t  rx_dma_id;
} bsp_uart_cfg_t;

err_t bsp_uart_init(bsp_uart_id_t id, const bsp_uart_cfg_t *p_cfg);
err_t bsp_uart_init_all(void);   /* 遍历内建配置表；等价于逐个 bsp_uart_init */
err_t bsp_uart_transmit(bsp_uart_id_t id, const uint8_t *p_data,
                        uint16_t len, uint32_t timeout_ms);
err_t bsp_uart_receive(bsp_uart_id_t id, uint8_t *p_data,
                       uint16_t len, uint32_t timeout_ms);
```

```c
/* bsp/bsp_uart.c 内部 */
static UART_HandleTypeDef huart1;
static UART_HandleTypeDef huart2;
static UART_HandleTypeDef huart3;

static UART_HandleTypeDef * const g_uart_map[BSP_UART_COUNT] = {
    [BSP_UART_DEBUG]  = &huart1,
    [BSP_UART_MODULE] = &huart2,
    [BSP_UART_RS485]  = &huart3
};

err_t bsp_uart_transmit(bsp_uart_id_t id, const uint8_t *p_data,
                        uint16_t len, uint32_t timeout_ms)
{
    if (id >= BSP_UART_COUNT || p_data == NULL || len == 0U) {
        return ERR_INVALID_PARAM;
    }
    HAL_StatusTypeDef hal = HAL_UART_Transmit(g_uart_map[id], (uint8_t *)p_data,
                                               len, timeout_ms);
    return bsp_hal_status_to_err(hal);
}
```

要点：

- `bsp_uart.c` 只有一份；多个 UART 用枚举 ID 区分，不写 `bsp_uart1.c`/`bsp_uart2.c`。
- `g_uart_map` 把 ID 映射到 **该 MCU/库**的具体句柄。
- 公开 API 返回 `err_t`；`HAL_StatusTypeDef` 只出现在 BSP 实现内部，由内部函数映射。
- 对上层隐藏“用哪个 UART 实例、DMA 还是轮询、中断优先级多少”。
- 同样的模式用于 I2C、SPI、ADC、PWM、TIM、EXTI、DMA、GPIO。

### 3.2 多实例配置归属

- 实例数量：`BSP_UART_COUNT`、`BSP_I2C_COUNT`、`BSP_SPI_COUNT`、`BSP_DMA_COUNT`。
- 引脚：`bsp/board/bsp_pin_map.h`（例如 `BSP_UART1_TX_GPIO_PORT`/`..._PIN`）。
- 波特率、DMA 通道、优先级、缓冲区大小：`bsp/board/bsp_config.h` 或 `bsp_*_cfg_t`。
- 每个实例的 DMA/回调/上下文独立，不能共用一个“全局回调变量”。
- 多个 UART 可以同时运行，互不覆盖状态；需要线程安全时在 BSP 内提供锁/由 middleware 适配。
- 每个外设模块可提供 `bsp_xxx_init_all()` 遍历内建配置表；也允许单个 `bsp_xxx_init(id, cfg)` 按需初始化。

### 3.3 I2C / SPI 同一模式

```c
typedef enum {
    BSP_I2C_SENSOR = 0,
    BSP_I2C_EEPROM,
    BSP_I2C_COUNT
} bsp_i2c_id_t;

typedef struct {
    uint32_t speed_hz;
    uint8_t  use_software;   /* 0=硬件 I2C，1=软件 I2C */
} bsp_i2c_cfg_t;

err_t bsp_i2c_init(bsp_i2c_id_t id, const bsp_i2c_cfg_t *p_cfg);
err_t bsp_i2c_write(bsp_i2c_id_t id, uint8_t addr7,
                    const uint8_t *p_data, uint16_t len, uint32_t timeout_ms);
err_t bsp_i2c_read(bsp_i2c_id_t id, uint8_t addr7,
                   uint8_t *p_data, uint16_t len, uint32_t timeout_ms);

typedef enum {
    BSP_SPI_FLASH = 0,
    BSP_SPI_DISPLAY,
    BSP_SPI_COUNT
} bsp_spi_id_t;

typedef struct {
    uint32_t clock_hz;
    uint8_t  mode;           /* CPOL/CPHA */
    uint8_t  tx_dma_id;      /* 0xFF=不使用 */
    uint8_t  rx_dma_id;
} bsp_spi_cfg_t;

err_t bsp_spi_init(bsp_spi_id_t id, const bsp_spi_cfg_t *p_cfg);
err_t bsp_spi_transfer(bsp_spi_id_t id, const uint8_t *p_tx, uint8_t *p_rx,
                       uint16_t len, uint32_t timeout_ms);
```

- 多个 I2C 实例可以分别配置为硬件/软件；多个 SPI 实例各有自己的片选/时钟/DMA。
- 公开 API 同样用 `err_t`，不暴露厂商句柄。

### 3.4 GPIO 也用资源 ID（驱动不碰引脚）

```c
typedef enum {
    BSP_PIN_LED = 0,
    BSP_PIN_DHT11,
    BSP_PIN_KEY1,
    BSP_PIN_COUNT
} bsp_pin_id_t;

typedef enum {
    BSP_GPIO_MODE_INPUT = 0,
    BSP_GPIO_MODE_OUTPUT_PP,
    BSP_GPIO_MODE_OUTPUT_OD
} bsp_gpio_mode_t;

err_t bsp_gpio_init(bsp_pin_id_t id, bsp_gpio_mode_t mode);
err_t bsp_gpio_write(bsp_pin_id_t id, uint8_t level);
err_t bsp_gpio_read(bsp_pin_id_t id, uint8_t *p_level);
```

- 引脚 ID → 实际端口的映射放 `bsp/board/bsp_pin_map.h` 或 `bsp_gpio.c` 内部。
- 驱动只保存 `bsp_pin_id_t`，不出现端口/引脚宏。
- 板载 LED/按键/蜂鸣器可用 GPIO ID 封装成 BSP 板级接口。

## 4. DMA 与其他片上外设

### 4.1 DMA

- BSP 提供 DMA 的公共 API 或由 UART/SPI 等总线内部管理；不把 DMA 厂商句柄泄漏到上层。
- 多通道/多实例必须显式配置，不能让所有 UART 共用同一个 TX DMA 通道。
- API 示例：`bsp_dma_init(id, cfg)`、`bsp_dma_start(id, src, dst, len)`、`bsp_dma_stop(id)`、`bsp_dma_remaining(id)`。
- UART RX DMA + 空闲中断：BSP 在事件/错误回调里重挂接收；上层只收回调/队列。
- 回调在 ISR 中执行时只做轻量投递；禁止长循环、阻塞、加互斥锁、耗时解析。
- DMA 缓冲生命周期、所有权、cache/对齐约束写进接口注释；不要返回栈缓冲地址。

### 4.2 ADC

- 一个 ADC 模块一套 API：`bsp_adc_id_t` 对应“业务通道/用途”，内部映射到 ADC 实例 + 通道；不要为每个通道复制 `bsp_adc1.c`。
- 支持轮询/中断/DMA 时，在配置中显式选择模式；API 最小集合：
  `bsp_adc_init(id, cfg)`、`bsp_adc_start(id)`、`bsp_adc_read(id, &value, timeout)`、`bsp_adc_register_cb(id, cb, ctx)`。
- 回调在 ISR/任务哪个上下文执行必须写注释；回调只做轻量投递；转换值单位/分辨率/参考电压写清。
- 连续模式/DMA 缓冲区由 BSP 所有，生命周期覆盖启动到停止；不要返回栈缓冲；停止/销毁前先关 DMA/中断。
- 多通道扫描/序列、过采样、校准、参考源属于 BSP/芯片配置；业务阈值/迟滞/滤波属于 app。
- ADC 与 DMA 通道的对应关系写入 `bsp_config.h`；避免和 UART/SPI 的 DMA 通道冲突。

### 4.3 PWM

- 每个 PWM 资源 ID 对应一个定时器/通道组合；内部映射到定时器实例 + 通道，共用定时器的多个通道要明确频率关系。
- API 最小集合：`bsp_pwm_init(id, cfg)`、`bsp_pwm_start(id)`、`bsp_pwm_stop(id)`、`bsp_pwm_set_duty(id, permille)`、`bsp_pwm_set_frequency(id, hz)`。
- 占空比用千分比（0..1000）或明确单位，避免 float；设置值要检查范围。
- 修改频率/占空比时选择安全更新点（定时器更新事件/影子寄存器），避免半周期毛刺；不能保证时在注释写清。
- 停止 PWM 的默认输出电平/引脚状态要明确（蜂鸣器/背光/风扇不能悬空乱跳）。
- 频率超范围返回 `ERR_OUT_OF_RANGE`；不要用忙等实现 PWM。

### 4.4 TIM

- API 最小集合：`bsp_tim_init(id, cfg)`、`bsp_tim_start(id)`、`bsp_tim_stop(id)`、`bsp_tim_register_cb(id, cb, ctx)`、`bsp_tim_elapsed_us(id, &us)`。
- 明确单次/周期、溢出行为、计数宽度、时钟源；周期/分频由 BSP 配置，单位用 `us`/`ms`。
- 不要占用 RTOS/HAL 的系统 tick 定时器；如果与 RTOS tick 共用，必须写清并做冲突检查。
- 回调在 ISR 中只投递/置标志；超时/捕获业务在任务/主循环做。
- 计时器与软件定时器（middleware）分工写清：短时硬件精确定时用 BSP，长周期/可复用调度用 middleware。

### 4.5 EXTI

- API 最小集合：`bsp_exti_init(id, cfg)`、`bsp_exti_enable(id)`、`bsp_exti_disable(id)`、`bsp_exti_register_cb(id, cb, ctx)`。
- 每个 ID 映射到引脚 + 触发沿 + NVIC 优先级；回调带 `p_ctx`。
- ISR 中清除 pending、只记录/投递事件；消抖、长短按、业务判断放 app/middleware，不在 BSP 写 debounce 状态机。
- 同一 EXTI 线的多个引脚/多个实例冲突要在板级配置检查；优先级不能高于 RTOS 调度所需的安全等级。
- 回调可能在极短时间内连续触发；注释写清最小间隔/消抖责任，必要时在 app 层限频。

## 5. BSP 公共 API 约束

- 不暴露 `UART_HandleTypeDef`/`I2C_HandleTypeDef`/`TIM_HandleTypeDef`/寄存器类型/引脚宏。
- 公开头只包含 `common/err.h`（及标准类型）；不包含 middleware/drivers/app 的头；BSP 不依赖 middleware。
- 对上返回 `err_t`；不返回 `HAL_StatusTypeDef`。
- 所有可失败函数检查：`id < COUNT`、指针非空、长度非零/不超缓冲、超时合理。
- 驱动/应用不直接调用 HAL；只有 BSP 实现内部调用 HAL/LL/StdPeriph/寄存器。
- 时钟、中断、DMA 初始化顺序：时钟使能 → 复位 → GPIO/复用 → 外设配置 → DMA/中断使能。
- 板级初始化 `bsp_board_init()` 按顺序调用；应用只调用一次（或 RTOS 启动前调用）。

## 6. 板级初始化示例

```c
err_t bsp_board_init(void)
{
    err_t e = bsp_clock_init();
    if (e != ERR_OK) { return e; }
    e = bsp_irq_init();
    if (e != ERR_OK) { return e; }
    e = bsp_gpio_init_all();
    if (e != ERR_OK) { return e; }
    e = bsp_dma_init_all();
    if (e != ERR_OK) { return e; }
    e = bsp_uart_init_all();
    if (e != ERR_OK) { return e; }
    e = bsp_spi_init_all();
    if (e != ERR_OK) { return e; }
    e = bsp_i2c_init_all();
    if (e != ERR_OK) { return e; }
    return bsp_flash_init();
}
```

## 7. BSP 自检

- [ ] BSP 只做板级/片上资源，没有设备协议/业务状态机
- [ ] 同类外设一套 `.c/h` + ID 枚举；没有每个实例一套 BSP
- [ ] UART/I2C/SPI/DMA 都支持多实例/多通道，DMA 通道不冲突
- [ ] ADC/PWM/TIM/EXTI 有 ID 映射、回调上下文、范围检查与停止/清理路径
- [ ] PWM 停止输出安全、频率/占空比单位与更新安全点明确
- [ ] ADC/DMA 缓冲生命周期、TIM 与 RTOS tick 冲突已检查
- [ ] EXTI 消抖/业务判断不在 BSP，ISR 只投递
- [ ] 公开头不出现 HAL/StdPeriph 句柄/寄存器类型
- [ ] 公开 API 返回 `err_t`，错误能映射并传播
- [ ] 初始化顺序正确；有超时/错误回滚
- [ ] 引脚、时钟、DMA、中断配置来自 `bsp/board/`
- [ ] 不依赖厂商专属初始化钩子文件
- [ ] 换 MCU/换板只改 BSP 与板级配置
- [ ] 所有实例的回调/上下文/状态相互独立
