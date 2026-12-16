# STM32F103C8T6（LQFP48）引脚资源全表

> **使用边界**：本表是 **LQFP48 / F103C8T6 的速查索引**，不是最终依据。
> - 该脚是否支持目标复用功能 → 以数据手册 AF 表 / CubeMX 为准
> - 开发板是否引出、是否被板载 LED/USB/晶振占用 → 以开发板原理图为准
> - 换型号或换封装（LQFP64/100）→ 必须重做引脚库存表
>
> 完整判定流程与 7 类"不支持"情况见 `pin-safety.md`。

> 用途：分配引脚时逐脚核对。**非 F103C8T6 请查对应型号数据手册或用 CubeMX，不要照搬本表。**
> 5V 容忍（FT）只表示数字输入可耐 5V，**ADC 模拟功能一律不耐 5V**。

## 一、全 48 脚资源表

| 脚号 | 引脚 | 主要复用功能 | ADC | 定时器 | 5V 容忍 | 备注 |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | VBAT | 备份电源 | — | — | — | 接 3.3V 或纽扣电池 |
| 2 | PC13 | TAMPER-RTC / GPIO | — | — | 是 | 驱动弱（≤3mA，2MHz），只做 LED 等小电流 |
| 3 | PC14 | OSC32_IN / GPIO | — | — | 是 | 用 RTC 晶振时不可作 GPIO |
| 4 | PC15 | OSC32_OUT / GPIO | — | — | 是 | 同上 |
| 5 | PD0 | OSC_IN | — | — | — | 外部 8MHz 晶振，勿动 |
| 6 | PD1 | OSC_OUT | — | — | — | 外部 8MHz 晶振，勿动 |
| 7 | NRST | 复位 | — | — | — | 低电平复位，可接按键 |
| 8 | VSSA | 模拟地 | — | — | — | ADC 参考地 |
| 9 | VDDA | 模拟电源 | — | — | — | 接 3.3V，建议加 100nF+10nF |
| 10 | PA0 | WKUP / USART2_CTS / TIM2_CH1 | IN0 | TIM2_CH1 | 否 | 唤醒脚，慎用 |
| 11 | PA1 | USART2_RTS / TIM2_CH2 | IN1 | TIM2_CH2 | 否 | |
| 12 | PA2 | USART2_TX / TIM2_CH3 | IN2 | TIM2_CH3 | 否 | 常用作 USART2 TX |
| 13 | PA3 | USART2_RX / TIM2_CH4 | IN3 | TIM2_CH4 | 否 | 常用作 USART2 RX |
| 14 | PA4 | SPI1_NSS / USART2_CK | IN4 | — | 否 | |
| 15 | PA5 | SPI1_SCK | IN5 | — | 否 | |
| 16 | PA6 | SPI1_MISO / TIM3_CH1 | IN6 | TIM3_CH1 | 否 | |
| 17 | PA7 | SPI1_MOSI / TIM3_CH2 | IN7 | TIM3_CH2 | 否 | |
| 18 | PB0 | TIM3_CH3 | IN8 | TIM3_CH3 | 否 | |
| 19 | PB1 | TIM3_CH4 | IN9 | TIM3_CH4 | 否 | 常用 ADC（电位器/光敏） |
| 20 | PB2 | BOOT1 / GPIO | — | — | 否 | 启动配置脚，上电电平影响启动模式 |
| 21 | PB10 | I2C2_SCL / USART3_TX | — | — | 是 | 用作 GPIO 会占用 USART3 |
| 22 | PB11 | I2C2_SDA / USART3_RX | — | — | 是 | 同上 |
| 23 | VSS_1 | 数字地 | — | — | — | |
| 24 | VDD_1 | 数字电源 | — | — | — | 3.3V |
| 25 | PB12 | SPI2_NSS / I2C2_SMBA / USART3_CK / TIM1_BKIN | — | TIM1_BKIN | 是 | |
| 26 | PB13 | SPI2_SCK / USART3_CTS / TIM1_CH1N | — | TIM1_CH1N | 是 | |
| 27 | PB14 | SPI2_MISO / USART3_RTS / TIM1_CH2N | — | TIM1_CH2N | 是 | |
| 28 | PB15 | SPI2_MOSI / TIM1_CH3N | — | TIM1_CH3N | 是 | 常被误用，注意 SPI2 |
| 29 | PA8 | USART1_CK / TIM1_CH1 / MCO | — | TIM1_CH1 | 是 | |
| 30 | PA9 | USART1_TX / TIM1_CH2 | — | TIM1_CH2 | 是 | **保留给调试串口 TX** |
| 31 | PA10 | USART1_RX / TIM1_CH3 | — | TIM1_CH3 | 是 | **保留给调试串口 RX** |
| 32 | PA11 | USBDM / CAN_RX / USART1_CTS / TIM1_CH4 | — | TIM1_CH4 | 是 | 不用 USB/CAN 时可作 GPIO |
| 33 | PA12 | USBDP / CAN_TX / USART1_RTS / TIM1_ETR | — | — | 是 | 同上 |
| 34 | PA13 | JTMS / SWDIO | — | — | 是 | **SWD 数据，保留调试** |
| 35 | VSS_2 | 数字地 | — | — | — | |
| 36 | VDD_2 | 数字电源 | — | — | — | 3.3V |
| 37 | PA14 | JTCK / SWCLK | — | — | 是 | **SWD 时钟，保留调试** |
| 38 | PA15 | JTDI / TIM2_CH1 / SPI1_NSS | — | TIM2_CH1 | 是 | 需禁用 JTAG 才能作 GPIO |
| 39 | PB3 | JTDO / TRACESWO / TIM2_CH2 / SPI1_SCK | — | TIM2_CH2 | 是 | 需禁用 JTAG |
| 40 | PB4 | NJTRST / TIM3_CH1 / SPI1_MISO | — | TIM3_CH1 | 是 | 需禁用 JTAG |
| 41 | PB5 | I2C1_SMBA / TIM3_CH2 / SPI1_MOSI | — | TIM3_CH2 | 是 | |
| 42 | PB6 | I2C1_SCL / TIM4_CH1 / USART1_TX(remap) | — | TIM4_CH1 | 是 | **I2C1 SCL** |
| 43 | PB7 | I2C1_SDA / TIM4_CH2 / USART1_RX(remap) | — | TIM4_CH2 | 是 | **I2C1 SDA** |
| 44 | BOOT0 | 启动模式 | — | — | — | 默认下拉；接 3.3V 进 ISP |
| 45 | PB8 | TIM4_CH3 / I2C1_SCL(remap) / CAN_RX | — | TIM4_CH3 | 是 | **PWM 常用** |
| 46 | PB9 | TIM4_CH4 / I2C1_SDA(remap) / CAN_TX | — | TIM4_CH4 | 是 | PWM 次选 |
| 47 | VSS_3 | 数字地 | — | — | — | |
| 48 | VDD_3 | 数字电源 | — | — | — | 3.3V |

## 二、按外设分组

### PWM（定时器通道，必须按通道选）

| 定时器 | CH1 | CH2 | CH3 | CH4 |
| --- | --- | --- | --- | --- |
| TIM1 | PA8 | PA9 | PA10 | PA11 |
| TIM2 | PA0 | PA1 | PA2 | PA3 |
| TIM3 | PA6 | PA7 | PB0 | PB1 |
| TIM4 | PB6 | PB7 | PB8 | PB9 |

> TIM1 还有互补输出 CH1N~CH3N（PB13/PB14/PB15）与 BKIN（PB12），一般用不到。
> 同一 TIM 的通道共用一个频率；舵机 50Hz 与风扇 kHz 级 PWM **不要放同一个 TIM**。

### USART

| 串口 | TX | RX | 建议 |
| --- | --- | --- | --- |
| USART1 | PA9 | PA10 | **调试打印专用，不给模块** |
| USART2 | PA2 | PA3 | 首选给通信模块 |
| USART3 | PB10 | PB11 | 次选（与 I2C2 复用） |

### I2C

| I2C | SCL | SDA | 说明 |
| --- | --- | --- | --- |
| I2C1（硬件） | PB6 | PB7 | 与 TIM4_CH1/CH2 复用 |
| I2C1（重映射） | PB8 | PB9 | 与 TIM4_CH3/CH4 复用 |
| I2C2 | PB10 | PB11 | 与 USART3 复用 |
| 软件 I2C | 任意两 GPIO | | 无硬件 I2C 问题时优先硬件；软件 I2C 需注明 |

### SPI

| SPI | NSS | SCK | MISO | MOSI |
| --- | --- | --- | --- | --- |
| SPI1 | PA4 | PA5 | PA6 | PA7 |
| SPI2 | PB12 | PB13 | PB14 | PB15 |

### ADC（12 位，10 个外部通道）

| 通道 | 引脚 | 通道 | 引脚 |
| --- | --- | --- | --- |
| IN0 | PA0 | IN5 | PA5 |
| IN1 | PA1 | IN6 | PA6 |
| IN2 | PA2 | IN7 | PA7 |
| IN3 | PA3 | IN8 | PB0 |
| IN4 | PA4 | IN9 | PB1 |

### CAN / USB

| 功能 | 引脚 | 说明 |
| --- | --- | --- |
| CAN_RX | PA11 或 PB8（重映射） | 需收发器 |
| CAN_TX | PA12 或 PB9（重映射） | 需收发器 |
| USB D- | PA11 | 不用 USB 时可作 GPIO |
| USB D+ | PA12 | 同上 |

## 三、必须保留 / 慎用

| 引脚 | 原因 | 建议 |
| --- | --- | --- |
| PA13 / PA14 | SWDIO / SWCLK | **永远保留**，否则无法下载调试 |
| PA9 / PA10 | USART1 调试串口 | 优先保留，方便 printf 排错 |
| PD0 / PD1 | 外部晶振 | 不要动（除非用内部时钟） |
| PC14 / PC15 | RTC 晶振（如装） | 用 RTC 时不可作 GPIO |
| BOOT0（脚 44） | 启动模式 | 保持可访问，默认下拉 |
| PB2 | BOOT1 | 上电电平影响启动，作 GPIO 前确认电路 |
| PA15 / PB3 / PB4 | JTAG | 作 GPIO 需 `GPIO_Remap_SWJ_JTAGDisable` 并写进文档 |
| PC13 | 驱动弱 | 只做 LED，不做蜂鸣器/继电器 |
| VDDA / VSSA | 模拟供电 | 接 3.3V/GND，加去耦；不接会影响 ADC |

## 四、复用冲突矩阵（易踩坑）

| 引脚 | 冲突 | 处理 |
| --- | --- | --- |
| PA0 | TIM2_CH1 / ADC_IN0 / WKUP | 二选一；做 ADC 就不能做 PWM |
| PA1 | TIM2_CH2 / ADC_IN1 | 同上 |
| PA2/PA3 | USART2 / TIM2_CH3/CH4 / ADC | 优先 USART2，别再当 PWM/ADC |
| PA4~PA7 | SPI1 / ADC_IN4~7 | 用 SPI 就不能做模拟输入 |
| PA6/PA7 | SPI1 / TIM3_CH1/CH2 / ADC | 三选一 |
| PB0/PB1 | TIM3_CH3/CH4 / ADC_IN8/9 | 二选一 |
| PB6/PB7 | I2C1 / TIM4_CH1/CH2 | 优先 I2C（OLED 常用） |
| PB8/PB9 | TIM4_CH3/CH4 / I2C1(remap) / CAN | 三选一 |
| PB10/PB11 | USART3 / I2C2 | 二选一 |
| PB12~PB15 | SPI2 / USART3 / TIM1 互补 | 多选一 |
| PA9/PA10 | USART1 / TIM1_CH2/CH3 | 保留 USART1 |
| PA11/PA12 | USB / CAN / USART1 流控 / TIM1_CH4 | 不用 USB/CAN 才可挪作他用 |
| PA13/PA14 | SWD | 保留 |
| PA15/PB3/PB4 | JTAG | 禁用 JTAG 后可用 |
| PC13/14/15 | RTC / 弱驱动 | 小电流或不用 |

## 五、常见模块推荐引脚（参考，不是死规定）

| 模块 | 接口 | 推荐引脚 | 为什么 |
| --- | --- | --- | --- |
| OLED SSD1306 | I2C | PB6/PB7 | 硬件 I2C1 默认脚，成对、地址 0x3C |
| DHT11 | 单总线 | PA11 / PB12 | 普通 GPIO + 上拉；PA11 不用 USB 即可 |
| 风扇（PWM） | TIM 通道 | PB8（TIM4_CH3） | 默认 PWM 脚，避开 I2C |
| 舵机 | 50Hz PWM | PB8 / PB9 | 单独定时器通道，独立 5V |
| ESP8266 | USART | PA2/PA3（USART2） | USART1 留调试；3.3V 供电 |
| 蓝牙 HC-05 | USART | PB10/PB11（USART3） | 次选串口 |
| 电位器 | ADC | PB1（ADC_IN9） | 模拟通道，远离数字复用 |
| 光敏 | ADC | PB0（ADC_IN8） | 同上 |
| 按键 ×N | GPIO | PB12~PB15 / PA15 | 相邻、普通 GPIO；PA15 需禁 JTAG |
| 蜂鸣器 | GPIO | PB5 / PA8 | 避免占用串口复用脚 |
| 继电器 | GPIO | PA8 / PB5 | 只做控制，驱动由模块负责 |
| MPU6050 | I2C | PB6/PB7（与 OLED 共总线） | 地址 0x68 与 0x3C 不冲突 |
| SD 卡 | SPI | PA4~PA7（SPI1） | 需 CS 单独一脚 |

## 六、其他 STM32 型号怎么办

1. 先看硬件清单写的型号，**以该型号数据手册为准**
2. 用 STM32CubeMX 选型号 → 点引脚看可用外设，最稳
3. 找不到手册/工具时，**停下来让用户提供引脚定义**，不要凭记忆分配
4. 换型号后必须重做：
   - 引脚复用表（同名外设脚可能不同）
   - 5V 容忍（不同系列不同）
   - 定时器/串口数量
   - 封装引脚数（48/64/100…）
5. 文档里注明"依据 XX 型号数据手册第 X 节"，便于复核

## 七、电气注意

- **ADC 脚不耐 5V**：PA0~PA7、PB0、PB1 做模拟输入时，5V 信号必须分压到 ≤3.3V
- **FT 只保数字**：5V 容忍脚做数字输入可以，做 ADC 不行
- **PC13 弱驱动**：≤3mA，只点 LED
- **BOOT0**：默认下拉；要 ISP 下载才接高
- **VDDA**：不接或滤波不好会导致 ADC 读数漂移
- **总电流**：F103C8T6 单脚 ≤20mA（推荐 ≤8mA），整板 3.3V 由 LDO 决定
- **ESP8266**：3.3V、峰值 300mA+，必须独立去耦，不能接 5V
