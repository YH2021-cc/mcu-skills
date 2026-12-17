# 案例一：智能温控风扇（面包板 · 六步法全流程）

输入：
- 硬件选型清单：DHT11、0.96" OLED、模块化风扇、按键×3、有源蜂鸣器、10K 电位器、ESP8266 ESP-01S、STM32F103C8T6、面包板套装
- 功能拆解文档：7 个硬件模块（编号 1～7）+ 应用逻辑
- 搭建方式：面包板；电源：USB 5V

## ① 输入校验

| 检查 | 结论 |
| --- | --- |
| 硬件清单 | ✅ 7 个功能模块 + 主控/下载器/电源 |
| 拆解文档 | ✅ 模块 ID/seq、接口契约齐备 |
| 平台 | STM32F103C8T6（用户在本例中已确认选择；不是默认值） |
| 搭建方式 | 面包板 |
| 执行器形态 | 模块化风扇（自带驱动），信号直连 |

## ② 资源盘点

| 模块 | 信号脚 | 特殊外设 | 电源 |
| --- | --- | --- | --- |
| DHT11 | 1 | 单总线（GPIO+上拉） | 3.3V |
| OLED | 2 | I2C | 3.3V |
| 风扇 | 1 | PWM | 5V |
| 按键 ×3 | 3 | GPIO | — |
| 蜂鸣器 | 1 | GPIO | 3.3V |
| 电位器 | 1 | ADC | 3.3V |
| ESP8266 | 2 | USART | 3.3V |

合计 11 个信号脚；需要 1 路 I2C、1 路 USART、1 路 ADC、1 路 PWM、6 个普通 GPIO。F103C8T6 资源充足（37 GPIO）。

## ③ 引脚分配（含理由）

| 模块 | 信号 | 引脚 | 复用 | 方向 | 电平 | 5V 容忍 | 理由 |
| --- | --- | --- | --- | --- | --- | --- | --- |
| DHT11 | DATA | PA11 | GPIO | →MCU | 3.3V | 是 | 普通 GPIO 即可；PA11 不用 USB 时可作 GPIO，且是 FT 脚 |
| OLED | SCL | PB6 | I2C1_SCL | MCU→ | 3.3V | 是 | 硬件 I2C1 默认脚，成对；避开 TIM4 冲突 |
| OLED | SDA | PB7 | I2C1_SDA | ↔ | 3.3V | 是 | 同上 |
| 风扇 | PWM | PB8 | TIM4_CH3 | MCU→ | 5V | 是 | PWM 必须用 TIM 通道；PB8 默认脚，避开 I2C1 与 USART3；PB9 留给舵机/扩展 |
| 按键1 | KEY1 | PB12 | GPIO | →MCU | 3.3V | 是 | 普通 GPIO、相邻成组、远离 SWD；PB12~14 复用的 SPI2/USART3 本项目不用 |
| 按键2 | KEY2 | PB13 | GPIO | →MCU | 3.3V | 是 | 同上 |
| 按键3 | KEY3 | PB14 | GPIO | →MCU | 3.3V | 是 | 同上 |
| 蜂鸣器 | I/O | PB5 | GPIO | MCU→ | 3.3V | 是 | 普通 GPIO；PB5 为 I2C1_SMBA/SPI1_MOSI 复用，本项目不用；不占串口 |
| 电位器 | OUT | PB1 | ADC1_IN9 | →MCU | 0～3.3V | 否 | 必须模拟通道；PB1 未复用；PA0~PA7 留作扩展 ADC |
| ESP8266 | TX | PA3 | USART2_RX | →MCU | 3.3V | 否 | USART2 默认脚；USART1 保留调试；PA2/PA3 复用的 TIM2 本项目不用 |
| ESP8266 | RX | PA2 | USART2_TX | MCU→ | 3.3V | 否 | 同上 |

**保留**：PA13/PA14（SWD）、PA9/PA10（调试串口）、PD0/PD1（晶振）、BOOT0。
**预留**：PA0、PA1、PA15、PB0、PB3、PB4、PB9、PB10/PB11（USART3 备用）、PB15。
**JTAG**：本分配未用 PA15/PB3/PB4，无需禁用 JTAG。

**决策记录**：

| 决策 | 候选 | 选择 | 放弃原因 |
| --- | --- | --- | --- |
| PWM 脚 | PB8 / PB9 | PB8 | PB9 留给第二路 PWM |
| WiFi 串口 | USART2 / USART3 | USART2 | USART3 的 PB10/PB11 与 I2C2 复用，留给扩展 |
| 蜂鸣器 | PB5 / PA8 | PB5 | PA8 可作 MCO/定时器，留作扩展 |

## ④ 冲突与电气检查

| # | 检查 | 结论 |
| --- | --- | --- |
| 1 | 重复占用 | ✅ 无 |
| 2 | 定时器冲突 | ✅ 仅风扇用 TIM4_CH3 |
| 3 | 串口一对一 | ✅ ESP 独占 USART2，USART1 留调试 |
| 4 | I2C 成对/地址 | ✅ PB6/PB7，OLED 0x3C，模块带上拉 |
| 5 | ADC 纯净 | ✅ PB1 仅作 ADC |
| 6 | 5V 容忍 | ✅ 全部 3.3V 信号；风扇 PWM 输入 3.3V 兼容 |
| 7 | SWD | ✅ PA13/PA14 保留 |
| 8 | JTAG | ✅ 未用 PA15/PB3/PB4 |
| 9 | BOOT0/PB2 | ✅ 未占用 |
| 10 | 驱动能力 | ✅ 蜂鸣器低电平触发/3.3V，无大电流 |
| 11 | 电源 | ⚠️ ESP 峰值 300mA+，USB 5V 需加 100µF；风扇 5V 单独供电 |
| 12 | 余量 | ✅ 剩余 ≥8 个 GPIO、1 路串口 |

## ⑤ 接线

### 电源树

```
USB 5V ─┬─ 5V：风扇模块 VCC
        ├─ AMS1117-3.3 ── 3.3V：OLED / DHT11 / ESP8266 / 电位器 / 蜂鸣器
        └─ GND：全部共地，ESP 电源脚并 100µF
```

### 逐模块接线

```
DHT11：VCC→3.3V，GND→GND，DATA→PA11（4.7k 上拉到 3.3V）
OLED： VCC→3.3V，GND→GND，SCL→PB6，SDA→PB7
风扇： VCC→5V，GND→GND，PWM→PB8（TIM4_CH3）
按键： 一脚→PB12/13/14，另一脚→GND（内部上拉）
蜂鸣器：VCC→3.3V，GND→GND，I/O→PB5（高电平响）
电位器：两端→3.3V/GND，中间→PB1（ADC1_IN9）
ESP8266：VCC→3.3V，GND→GND，TX→PA3(USART2_RX)，RX→PA2(USART2_TX)，CH_PD→3.3V（模块无上拉时）
```

### 接线总表

| 模块 | 模块脚 | MCU 脚 | 电源 | 线色 |
| --- | --- | --- | --- | --- |
| DHT11 | DATA | PA11 | 3.3V | 黄 |
| OLED | SCL | PB6 | 3.3V | 绿 |
| OLED | SDA | PB7 | 3.3V | 蓝 |
| 风扇 | PWM | PB8 | 5V | 黄 |
| 按键×3 | — | PB12/13/14 | — | 白 |
| 蜂鸣器 | I/O | PB5 | 3.3V | 黄 |
| 电位器 | OUT | PB1 | 3.3V | 绿 |
| ESP8266 | TX | PA3 | 3.3V | 绿 |
| ESP8266 | RX | PA2 | 3.3V | 蓝 |

## ⑥ 输出与验证

`智能温控风扇系统硬件搭建文档.md`

验证顺序：上电测 3.3V/5V → OLED 显示 → DHT11 手捏变化 → 风扇 50% → 按键串口打印 → 蜂鸣器响/停 → 电位器 0/50/100 → ESP 联网。

**风险**：ESP8266 峰值电流 → 100µF + 独立 LDO；PB5 是 I2C1_SMBA 复用，本项目不用；PA11 是 USB D- 复用，本项目不用 USB。
