# 显示配置参考（Display Profiles）

> 这是设计参考，不是硬件规格。最终必须使用硬件选型/实物确认的分辨率、色深、输入和内存。

| Profile | 典型分辨率 | 输入 | RGB565 单帧 | 说明 |
| --- | --- | --- | ---: | --- |
| 小尺寸方形/圆形 | 240×240 | 触摸/按键 | 112.5 KiB | 圆屏需安全区；控件少 |
| 常见小屏 | 320×240 | 触摸/按键 | 150 KiB | 低资源/HMI 基线；参考 LVGL Thermostat |
| 中等横屏 | 480×272 | 触摸 | 255 KiB | 卡片/图表可用；注意双缓冲 |
| 中等方形 | 480×480 | 触摸 | 450 KiB | 智能家居/仪表；RAM 压力大 |
| 大横屏 | 800×480 | 触摸 | 750 KiB | 需评估外部 RAM/GPU；参考 LVGL Printer |

计算：`W × H × 2 bytes`（RGB565 单帧）；双缓冲 ×2；局部缓冲按比例。

## 输入配置

| 输入 | 设计注意 |
| --- | --- |
| 触摸 | 控制目标大小/边距；gesture 与滚动冲突；坐标方向 |
| 按键 | 焦点顺序、长按/双击、返回；物理键数量有限 |
| 编码器 | 可见焦点、旋转方向、按下/返回；`lv_group` 思路 |
| 软键盘 | 中文/拼音输入、遮挡、屏幕可用高度、输入校验 |
| 鼠标/键盘 | 一般只用于 PC 模拟；不要作为 MCU 目标假设 |

## 通用规则

- 先确认输入能力，不能只看显示能力。
- 触摸目标不是固定像素常量；结合 DPI/物理尺寸。社区示例常用 40～56 px 作为参考，但要结合具体屏幕。
- 圆屏：四角不放关键内容；导航/返回要考虑安全区。
- e-paper：通常不适合高频动画；设计要偏静态并检查刷新模式。
- 低端 MCU：320×240、少图片、少动画、少阴影更稳；800×480 需单独做内存预算。

## 参考

- LVGL Demos: https://lvgl.io/demos
- LVGL FAQ: https://lvgl.github.io/open-docs/HTML/9.4/intro/introduction/faq.html
- Community display profiles: https://github.com/yuyun2000/M5Stack-Skills/blob/main/skills/uiflow2-ui-designer/references/display-profiles.md
- Community UI lint example: https://github.com/MaverickHQ/lcd349-kit/blob/main/plugin/skills/lcd349/SKILL.md
