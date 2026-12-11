# 案例：智能温控风扇（两套生成方案）

> 注意：本案例是**合并模式**示例（Driver+Port 合一），便于展示完整代码；新项目默认 Driver/Port 分离（`Driver/drv_<dev>.h` + `Port/port_<dev>.c`），见 `driver-patterns.md`。

输入：硬件搭建文档（引脚表）+ 功能拆解（模块卡片）。
模块：DHT11、OLED、模块化风扇（PWM）、按键×3、蜂鸣器、电位器、ESP8266。
命名：全小写 + 下划线；函数 `模块_对象_动作`；静态函数 `prv_`；结构体 `struct xxx`；变量行尾注释。

---

## 方案 A：Keil + 裸机 + 无 GUI（课设常见）

### ① 工程约定（节选）

```
构建：Keil MDK（.uvprojx）
运行：裸机（超级循环 + 非阻塞）
GUI：无
命名：snake_case + 前缀（图1）；结构体 struct xxx，不 typedef
注释：Doxygen + 变量行注释
结构：
  Core/       main.c, it.c
  Port/        port_pin_map.h, port_config.h, port_board, port_common, port_gpio,
              port_delay, port_usart, port_i2c, port_led, port_key, port_buzzer, port_adc
  Driver/ dht11, oled, fan, esp8266
  App/        app_main.c, app_system.c/h, app_tem_hum.c, app_status.c,
              app_time.c, app_control.c, app_config.h
```

### ② 生成文件

```
Core/main.c              → 调用 app_main_init(); while(1) app_main_poll();
Port/port_pin_map.h        → 引脚别名（<名>_GPIO_PORT / <名>_GPIO_PIN）
Port/port_config.h         → 总线/超时等板级参数
Port/port_gpio.c/h         → GPIO 抽象（port/pin 参数）
Port/port_delay.c/h        → 硬件延时（DWT/TIM/SysTick）
Port/port_usart.c/h        → USART1 调试打印
Port/port_i2c.c/h          → 软件 I2C（OLED），含总线锁
Port/port_led.c/h          → 板载 LED
Port/port_key.c/h          → 板载按键
Port/port_buzzer.c/h       → 板载蜂鸣器
Port/port_adc.c/h          → ADC 采样（板级）
Driver/dht11/dht11.c/h    → 温湿度器件驱动（dev/ops/cfg/state）
Driver/oled/oled.c/h      → OLED 显示驱动
Driver/fan/fan.c/h        → 风扇 PWM 驱动
Driver/esp8266/esp8266.c/h → WiFi 模块驱动
App/app_system.c/h       → 系统初始化：app_system_init → port_board_init
App/app_tem_hum.c/h      → 温湿度服务：封装 Driver/dht11
App/app_status.c/h       → 状态指示服务：封装 port_led
App/app_time.c/h         → 时基服务：封装 port_delay
App/app_config.h         → 业务参数（采样周期/阈值）
App/app_control.c/h      → 阈值/模式/告警逻辑（只收业务数值）
App/app_main.c           → 只编排 App 服务，不直接调 Port/Driver
```

### ③ 关键代码形态

`Port/port_pin_map.h`（引脚只在 Port）：

```c
#define DHT11_DATA_PORT     GPIOA      /* DHT11 数据端口 */
#define DHT11_DATA_PIN      GPIO_PIN_11 /* DHT11 数据引脚 */
#define OLED_SCL_PORT       GPIOB      /* OLED SCL 端口 */
#define OLED_SCL_PIN        GPIO_PIN_6 /* OLED SCL 引脚 */
#define OLED_SDA_PORT       GPIOB      /* OLED SDA 端口 */
#define OLED_SDA_PIN        GPIO_PIN_7 /* OLED SDA 引脚 */
#define FAN_PWM_PORT        GPIOB      /* 风扇 PWM 端口 */
#define FAN_PWM_PIN         GPIO_PIN_8 /* 风扇 PWM 引脚 */
```

`Port/port_config.h`（板级参数）：

```c
#define DHT11_TIMEOUT_MS    10         /* 单次读取超时，单位 ms */
#define I2C_TIMEOUT_MS      20         /* 总线锁超时，单位 ms */
```

`App/app_config.h`（只放业务参数）：

```c
#define DHT11_PERIOD_MS     1000       /* 业务采样周期，单位 ms */
#define TEMP_TARGET_C       30.0f      /* 目标温度，单位℃ */
```

`Driver/dht11/dht11.h` 接口（实例 + 虚表）：

```c
struct dht11_cfg {
    GPIO_TypeDef *data_port_ptr;   /* 数据脚端口，来自 Port */
    uint16_t data_pin;             /* 数据脚引脚，来自 Port */
    uint32_t timeout_ms;           /* 单次读取超时，单位 ms */
};

struct dht11_state {
    uint8_t is_ready;        /* 1=初始化完成 */
    uint32_t last_read_ms;   /* 上次读取时刻 */
    uint16_t err_count;      /* 连续错误计数 */
};

struct dht11_dev {
    const struct dht11_ops *ops_ptr;   /* 虚表 */
    const struct dht11_cfg *cfg_ptr;   /* 配置 */
    struct dht11_state state;          /* 实例状态 */
};

port_status_t dht11_init(struct dht11_dev *p_self, const struct dht11_cfg *p_cfg);
port_status_t dht11_read(struct dht11_dev *p_self, struct dht11_data *p_out);
```

`app_tem_hum.c`（App 服务，封装 Driver/dht11）：

```c
/* 换 DHT11 -> SHT30 只改 Driver/<器件> + 本文件 */
static struct dht11_dev s_dht11;   /* 温湿度实例 */
static const struct dht11_cfg s_dht11_cfg = {
    .data_port_ptr = DHT11_DATA_GPIO_PORT,
    .data_pin = DHT11_DATA_GPIO_PIN,
    .timeout_ms = 10U,
};
static struct app_tem_hum_data s_data;   /* 最近一次采样缓存 */
static uint8_t s_is_ready = 0;           /* 1=初始化完成 */

app_status_t app_tem_hum_init(void)
{
    if (dht11_init(&s_dht11, &s_dht11_cfg) != PORT_OK) {
        return APP_ERR_IO;
    }
    s_is_ready = 1;
    return APP_OK;
}

app_status_t app_tem_hum_update(void)
{
    struct dht11_data data;   /* 器件原始数据 */

    if (dht11_read(&s_dht11, &data) != PORT_OK) {
        return APP_ERR_IO;
    }
    s_data.temp_c = data.temp_c;
    s_data.humi_pct = data.humi_pct;
    return APP_OK;
}

app_status_t app_tem_get(float *p_temp_c)
{
    if (p_temp_c == 0 || s_is_ready == 0U) {
        return APP_ERR_PARAM;
    }
    *p_temp_c = s_data.temp_c;
    return APP_OK;
}
```

`app_main.c`（只调 App 服务，不 include Port/Driver）：

```c
#include "app_tem_hum.h"
#include "app_status.h"
#include "app_time.h"
/* 不再出现 dht11.h / HAL_GetTick / GPIO */

static uint32_t s_last_sample_ms = 0;   /* 上次采样时刻 */

void app_main_init(void)
{
    app_time_init();
    app_status_init();
    app_tem_hum_init();
}

void app_main_poll(void)
{
    uint32_t now_ms = app_time_ms_get();   /* App 时基服务 */

    if (now_ms - s_last_sample_ms >= DHT11_PERIOD_MS) {
        s_last_sample_ms = now_ms;

        if (app_tem_hum_update() == APP_OK) {
            float temp_c = 0.0f;   /* 当前温度 */
            if (app_tem_get(&temp_c) == APP_OK) {
                control_task(temp_c);
            }
        } else {
            app_status_set_fault(1);
        }
    }
}
```

### ④ Keil 集成

- 分组：Application / Port / Drivers
- Include：`Core/Inc`、`App`、`Port`、HAL 目录
- Define：`USE_HAL_DRIVER`、`STM32F103xB`
- 启动文件：`startup_stm32f103xb.s`
- 编译、下载、按验证表逐模块测

---

## 方案 B：CMake + FreeRTOS + LVGL（进阶）

### ① 工程约定（节选）

```
构建：CMake（arm-none-eabi + Ninja）
运行：FreeRTOS（任务化）
GUI：LVGL 8.x（SPI TFT）
命名：同上（snake_case + 前缀，struct 不 typedef）
任务：vTaskControl(4) / vTaskSensor(3) / vTaskComm(2) / vTaskUI(1)
结构：Core/Port/Driver/App/UI/Middleware/Config
```

### ② 生成文件

```
CMakeLists.txt、cmake/arm-none-eabi.cmake
Core/main.c                    → HAL_Init + app_main()
App/app_main.c                 → 创建队列/互斥/任务
App/app_tasks.c/h              → 四个任务
App/app_tem_hum.c/h            → 温湿度服务
App/app_status.c/h             → 状态指示服务
App/app_time.c/h               → 时基服务
App/app_config.h               → 业务参数
Port/port_pin_map.h              → 引脚宏（仅 Port）
Port/port_config.h               → 板级参数
Port/port_i2c.c/h                → 总线 + 互斥
Driver/dht11/dht11.c/h、Driver/oled/oled.c/h（可保留调试用）
UI/ui_init.c/h、ui_home.c/h
Middleware/FreeRTOS/…
Middleware/lvgl/…
```

### ③ 任务与通信形态

```c
/* app_main.c */
QueueHandle_t     g_sensor_queue;   /* 传感器数据队列 */
SemaphoreHandle_t g_i2c_mutex;      /* I2C 总线互斥 */

g_sensor_queue = xQueueCreate(8, sizeof(struct app_tem_hum_data));
g_i2c_mutex    = xSemaphoreCreateMutex();

xTaskCreate(vTaskSensor,  "sensor",  256, NULL, 3, NULL);
xTaskCreate(vTaskControl, "control", 256, NULL, 4, NULL);
xTaskCreate(vTaskComm,    "comm",    512, NULL, 2, NULL);
xTaskCreate(vTaskUI,      "ui",     1024, NULL, 1, NULL);
vTaskStartScheduler();
```

```c
/* vTaskSensor：周期采集，投递结构体（只调 App 服务） */
static void vTaskSensor(void *p_arg)
{
    struct app_tem_hum_data data;               /* 本次采样数据（业务类型） */
    TickType_t last_wake = xTaskGetTickCount(); /* 周期基准 */

    (void)p_arg;
    for (;;) {
        if (app_tem_hum_update() == APP_OK) {
            if (app_tem_get(&data.temp_c) == APP_OK &&
                app_humi_get(&data.humi_pct) == APP_OK) {
                data.tick_ms = app_time_ms_get();
                xQueueSend(g_sensor_queue, &data, 0);
            }
        }
        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(1000));
    }
}
```

```c
/* vTaskUI：LVGL 刷新，只在此任务操作对象 */
static void vTaskUI(void *p_arg)
{
    (void)p_arg;
    ui_init();
    for (;;) {
        lv_timer_handler();
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}
```

### ④ LVGL 对接

- `lv_port_disp.c`：SPI + DMA 刷屏，DMA 完成里 `lv_disp_flush_ready`
- `lv_tick_inc(1)` 放 SysTick 中断（或 UI 任务每 10ms 加 10）
- 业务更新界面：`xQueueSend(g_ui_queue, ...)`，UI 任务收到后调 `ui_home_update`

### ⑤ CMake 集成

- 源文件：Core/Port/Driver/App/UI + FreeRTOS + LVGL
- include：`lvgl`、`FreeRTOS/Source/include`、`portable/GCC/ARM_CM3`
- define：`USE_HAL_DRIVER`、`STM32F103xB`
- 链接：`FreeRTOSConfig.h` 堆 ≥ 16KB；LVGL 用 16 位色、小缓冲
- 编译验证：`cmake -B build -G Ninja && cmake --build build`

---

## 两套方案的共同点

- 命名/注释/错误码一致（`APP_OK`/`PORT_OK`、`app_tem_get`、`g_`/`s_`、`struct xxx`）
- app_main 只调 App 服务；Driver/Port 调用只出现在 app_tem_hum / app_status / app_time
- 引脚全部来自 `Port/port_pin_map.h` 且与硬件搭建文档一致
- 模块状态放在实例 `struct <器件>_dev` 内，无 extern 全局
- 变量/结构体成员都有行尾注释
- 等待都有超时；RTOS 下驱动不长时间阻塞
- 生成后过一遍自检清单（构建/混库/引脚/命名/注释/阻塞/文件作用域变量）
