# 常见模块目录（驱动生成参考）

> 下表"函数"列为**功能点**，实际命名按项目规范改写为 `模块_对象_动作`（如 `dht11_read`、`oled_screen_clear`、`fan_speed_set`），静态函数用 `prv_` 前缀。器件驱动放 `Components/<器件>/`，引脚以硬件搭建文档为准。

## 1. OLED SSD1306（0.96"/1.3"）

- 接口：软件 I2C（SCL/SDA 任意 GPIO）
- 参数：128×64，地址 0x3C（7 位），400kHz
- 函数：`oled_init`、`oled_screen_clear`、`oled_string_show`、`oled_num_show`、`oled_screen_refresh`
- 坑点：初始化序列固定（0xAE→0x81/0xFF→0xA1→0xA6→0xA8/0x3F→0xC8→0x8D/0x14→0xAF）；列地址有 2 列偏移；中文字库需真实取模，不能编造

## 2. DHT11

- 接口：单总线（DATA 1 脚，4.7k 上拉）
- 参数：温度 0～50℃（±2℃），湿度 20～90%RH；采样 ≥1s
- 函数：`dht11_init`、`dht11_read`
- 坑点：起始信号拉低 ≥18ms；响应要等 3 段（80us 低、80us 高、再低）；0/1 靠高电平 26～28us / 70us 区分；必须 us 延时

## 3. DS18B20

- 接口：单总线（DQ 1 脚，4.7k 上拉）
- 参数：-55～125℃，12 位 0.0625℃
- 函数：`ds18b20_init`、`ds18b20_temp_read`
- 坑点：ROM 命令时序严格；多器件需匹配 ROM；长线要加粗上拉

## 4. HC-SR04 超声波

- 接口：TRIG 输出 + ECHO 输入（5V 输出需分压）
- 参数：2～400cm，测距周期 ≥60ms
- 函数：`hcsr04_init`、`hcsr04_distance_measure`
- 坑点：TRIG 高电平 10us；ECHO 脉宽换算距离（cm = us/58）；无回波要超时返回错误

## 5. MPU6050

- 接口：I2C（地址 0x68）
- 参数：3 轴加速度 + 3 轴陀螺仪
- 函数：`mpu6050_init`、`mpu6050_raw_read`、`mpu6050_angle_read`
- 坑点：先唤醒（PWR_MGMT_1 清 sleep）；量程配置；I2C 卡死要超时复位

## 6. BH1750

- 接口：I2C（0x23）
- 参数：1～65535 lx
- 函数：`bh1750_init`、`bh1750_lux_read`
- 坑点：连续测量模式要等转换时间（120ms 级）

## 7. ESP8266（AT）

- 接口：USART（3.3V，峰值 300mA）
- 参数：AT 指令、+IPD 帧、MQTT
- 函数：`esp8266_init`、`esp8266_wifi_connect`、`esp8266_cmd_send`、`esp8266_ipd_get`
- 坑点：缓冲区按 `+IPD,<len>:` 精确取帧；发送等 `SEND OK`；不要在发送路径清接收缓冲；HAL 工程需改串口层但保留帧管理逻辑

## 8. HC-05 蓝牙

- 接口：USART（模块供电 3.6～6V，逻辑 3.3V）
- 函数：`hc05_init`、`hc05_data_send`、`hc05_data_receive`
- 坑点：AT 模式需 KEY 拉高；波特率默认 9600/38400

## 9. 舵机 SG90

- 接口：PWM 50Hz（1～2ms 脉宽对应 0～180°）
- 函数：`servo_init`、`servo_angle_set`
- 坑点：独立 5V 供电；堵转电流大；上电先给中位

## 10. TB6612 电机驱动

- 接口：2 路 PWM + 4 路方向 GPIO
- 函数：`motor_init`、`motor_speed_set(left, right)`
- 坑点：逻辑 VCC 接 3.3V 匹配电平；STBY 接高；电机电源单独；加减速限幅

## 11. 继电器

- 接口：GPIO
- 函数：`relay_init`、`relay_state_set`
- 坑点：上电默认关闭；线圈续流；触点侧与逻辑侧隔离

## 12. 蜂鸣器

- 有源：GPIO 高低电平；无源：PWM 频率
- 函数：`buzzer_init`、`buzzer_state_set`/`buzzer_tone_set`
- 坑点：低电平触发模块要确认；别用 PC13 直驱大电流

## 13. 按键

- 接口：GPIO 上拉
- 函数：`key_init`、`key_event_scan`（返回事件）
- 坑点：20ms 消抖；长按/短按要区分；扫描放 10ms 周期

## 14. 电位器/光敏（ADC）

- 接口：ADC 通道
- 函数：`adc_init`、`adc_channel_read`
- 坑点：多次采样平均；3.3V 参考；5V 信号必须分压

## 15. AT24C02

- 接口：I2C（0x50）
- 函数：`at24c02_data_read`/`at24c02_data_write`
- 坑点：页写边界；写周期 5ms；掉电保存前确认写完成

## 16. SD 卡（SPI）

- 接口：SPI + CS
- 函数：`sd_init`、`sd_block_write`/`sd_block_read`
- 坑点：3.3V 电平；FATFS 移植；写失败要重试

## 通用坑

- 先确认库类型（HAL/StdPeriph）再写 API
- 所有等待加超时
- 单总线/超声波必须 us 延时
- 共享 I2C/SPI 多器件加锁
- I2C 地址冲突先查表
- 中断里不做协议解析
