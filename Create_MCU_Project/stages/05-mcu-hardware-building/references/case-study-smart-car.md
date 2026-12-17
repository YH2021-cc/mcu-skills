# 案例二：循迹避障小车（PCB · 电池 · 双电机）

输入：硬件选型清单（PCB 模块化直插底板）；功能拆解：电机驱动、循迹×3、超声波、蓝牙、OLED、蜂鸣器、电池供电。

## ① 输入校验

| 检查 | 结论 |
| --- | --- |
| 硬件清单 | ✅ TB6612、TT 电机×2、TCRT5000×3、HC-SR04、HC-05、OLED、蜂鸣器、18650×2、MP1584 |
| 平台 | STM32F103C8T6（用户在本例中已确认选择；不是默认值） |
| 搭建方式 | PCB 模块化直插 |
| 电源 | 7.4V 电池 → 电机直供；MP1584 → 5V；AMS1117 → 3.3V |

## ② 资源盘点

| 模块 | 信号脚 | 特殊外设 |
| --- | --- | --- |
| TB6612 | 6（PWMA/PWMB/AIN1/AIN2/BIN1/BIN2） | 2 路 PWM + 4 GPIO |
| TCRT5000 ×3 | 3 | GPIO |
| HC-SR04 | 2 | GPIO + 定时器 |
| HC-05 | 2 | USART2 |
| OLED | 2 | I2C1 |
| 蜂鸣器 | 1 | GPIO |
| 电池检测 | 1 | ADC |

合计约 17 脚；需要 2 路 PWM、1 路 USART、1 路 I2C、1 路 ADC、若干 GPIO。够用。

## ③ 引脚分配（含理由）

| 模块 | 信号 | 引脚 | 复用 | 理由 |
| --- | --- | --- | --- | --- |
| TB6612 | PWMA | PB8 | TIM4_CH3 | PWM 必须用定时器通道；PB8 避开 I2C |
| TB6612 | PWMB | PB9 | TIM4_CH4 | 同一定时器、同频率，正好两路 |
| TB6612 | AIN1/AIN2 | PB12/PB13 | GPIO | 普通 GPIO，成组好走线 |
| TB6612 | BIN1/BIN2 | PB14/PB15 | GPIO | 同上 |
| TB6612 | STBY | 3.3V | — | 常使能，不占 GPIO |
| 循迹1~3 | OUT | PA11/PA12/PB0 | GPIO | 普通 GPIO；PA11/12 不用 USB/CAN，PB0 不用 ADC |
| HC-SR04 | TRIG | PA0 | GPIO | 普通输出；不用 ADC |
| HC-SR04 | ECHO | PA1 | GPIO | **5V 输出，1k+2k 分压**后接 PA1 |
| HC-05 | TX/RX | PA3/PA2 | USART2 | USART1 留调试 |
| OLED | SCL/SDA | PB6/PB7 | I2C1 | 硬件 I2C，地址 0x3C |
| 蜂鸣器 | I/O | PA8 | GPIO | 普通 GPIO；不用 MCO/TIM1 |
| 电池检测 | ADC | PB1 | ADC1_IN9 | 分压后测电池电压 |

**保留**：PA13/PA14（SWD）、PA9/PA10（USART1 调试）、BOOT0、PD0/PD1。
**预留**：PB5、PB10/PB11、PA4~PA7、PC13。

## ④ 冲突与电气检查

| 检查 | 结论 |
| --- | --- |
| 重复占用 | ✅ 无 |
| 定时器 | ✅ 两路 PWM 同 TIM4，同频；不影响其他 |
| 串口 | ✅ HC-05 独占 USART2；USART1 调试 |
| I2C | ✅ PB6/PB7，OLED 0x3C |
| ADC | ✅ PB1 仅电池检测；PA0/PA1 作数字用，未开 ADC |
| 5V 信号 | ⚠️ HC-SR04 Echo 5V → 必须分压 |
| SWD/JTAG | ✅ 保留 SWD；未用 JTAG 脚 |
| 电源 | ⚠️ 电机 2×1.2A 峰值 2.4A；逻辑 5V 约 150mA；电池需 ≥3A 放电 |
| 共地 | ⚠️ 电机地与逻辑地单点相连 |

## ⑤ 接线

### 电源树

```
18650×2 (7.4V) ─┬─ 保险丝 2A ── 开关 ── TB6612 VM（电机电源）
                └─ MP1584 ── 5V ── AMS1117 ── 3.3V（MCU/模块）
GND：电池负极、TB6612 GND、逻辑地单点相连
```

### 逐模块接线（要点）

```
TB6612：VM→7.4V，VCC→3.3V（逻辑电平与 MCU 匹配），GND→GND，PWMA→PB8，PWMB→PB9，
        AIN1/AIN2→PB12/PB13，BIN1/BIN2→PB14/PB15，STBY→3.3V
电机： 左电机→AO1/AO2，右电机→BO1/BO2（XH2.54 端子）
TCRT5000：VCC→3.3V，GND→GND，OUT→PA11/PA12/PB0
HC-SR04：VCC→5V，GND→GND，TRIG→PA0，ECHO→分压→PA1
HC-05： VCC→5V，GND→GND，TXD→PA3(USART2_RX)，RXD→PA2(USART2_TX)
OLED：  VCC→3.3V，GND→GND，SCL→PB6，SDA→PB7
蜂鸣器：VCC→3.3V，GND→GND，I/O→PA8
电池检测：7.4V（满电 8.4V）→ 20k/10k 分压（最大 ≈2.8V）→PB1
```

### 载板物料（节选）

| 物料 | 规格 | 数量 |
| --- | --- | --- |
| 主控排母 | 2×20P | 1 |
| 电机端子 | XH2.54 2P | 2 |
| 电池端子 | XH2.54 2P | 1 |
| 电源开关 | 自锁 | 1 |
| 保险丝 | 2A 自恢复 | 1 |
| 铜柱 | M3 | 4 |

## ⑥ 输出与验证

`智能小车系统硬件搭建文档.md`

验证顺序：上电测 7.4V/5V/3.3V → OLED 显示 → 蓝牙连上 → 电机低占空比转动 → 循迹三路 → 超声波距离 → 蜂鸣器。

**风险**：
- 电机噪声干扰传感器 → 电机电源与信号线分开、单点共地
- 电池跌压导致复位 → 选高倍率电池、加 100µF
- HC-SR04 Echo 5V → 分压后再进 PA1
- 电机堵转 → 软件限幅 + 保险丝
