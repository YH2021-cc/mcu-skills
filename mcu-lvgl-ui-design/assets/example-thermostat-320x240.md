# 示例：320×240 温控器 UI

> 这是 MVP 示例，用于说明 screen card / token / event / 预算应写到什么程度；不是某个产品的最终设计。

## 1. 约束

- 320×240 横屏、RGB565、电容触摸
- MCU：以实际硬件为准；内外部 RAM/Flash、主频、显示控制器/GPU/DMA 需来自硬件选型
- 显示缓冲需计算；320×240 RGB565 单帧约 150 KiB，目标 RAM 不足时改局部缓冲/降资源
- 无图片（或仅少量图标）；中文字体子集
- 版本：按项目锁定 LVGL 版本
- 主题：深色/浅色两套；组件共用 token，默认深色
- 目标：低资源、3 屏、少量动画

## 2. 屏幕清单

| ID | 名称 | 目的 | 主要操作 | 入口/返回 |
| --- | --- | --- | --- | --- |
| `SCR_HOME` | 主界面 | 当前温度/状态/开始停止 | 开始/停止 | 启动/主页 |
| `SCR_SETPOINT` | 目标设置 | 调整目标值 | 保存 | 主页/返回 |
| `SCR_ALARM` | 信息/告警 | 显示告警/故障 | 确认/返回 | 报警/返回 |

## 3. 导航

```mermaid
flowchart LR
    HOME[SCR_HOME] -->|设置| SET[SCR_SETPOINT]
    SET -->|保存/取消| HOME
    HOME -->|报警| ALARM[SCR_ALARM]
    ALARM -->|确认| HOME
```

- 返回键：设置页回主页；告警页先确认/返回。
- 报警显示不因普通点击静默消失。

## 4. 设计 token

- 背景：深色/浅色方案按产品
- 主色：一个强调色；危险/警告/成功各自语义色
- 字体：中文子集 + 数字字体；至少 2 档（主数值/正文）
- token 名称：`ui_color_bg`、`ui_color_text`、`ui_color_primary`、`ui_color_danger`、`ui_font_value`、`ui_font_body`
- 触摸目标按目标屏 DPI/尺寸计算；不要放 20px 小按钮

## 5. 屏幕卡摘要

### SCR_HOME

- 数据：当前值、目标值、状态、故障码
- 主操作：开始/停止
- 状态：正常/加载/空/错误/离线/报警
- 布局：顶部状态区；中部大数值；底部主操作 + 设置入口
- 事件：`UI_CMD_START`、`UI_CMD_STOP`、`UI_CMD_OPEN_SETTINGS`
- 焦点：主操作 → 设置 → 返回

### SCR_SETPOINT

- 数据：当前目标值、范围/步进
- 操作：加减/滑块/roller（按输入方式）；
- 事件：`UI_CMD_SET_TARGET`、`UI_CMD_CANCEL`
- 状态：编辑/保存成功/保存失败/范围错误

### SCR_ALARM

- 数据：告警码/文本/发生时间/恢复条件
- 操作：确认、返回
- 事件：`UI_CMD_ACK_ALARM`
- 状态：报警/已确认/已恢复

## 6. UI model 摘要

```c
typedef struct {
    int32_t current_value;
    int32_t target_value;
    uint16_t fault_code;
    uint8_t valid;
    uint8_t alarm_active;
} ui_model_t;
```

（具体类型/范围以项目为准；UI 不直接读传感器。）

## 7. 资源与性能

- 显示：320×240×2 = 150 KiB/帧；按所选缓冲策略计算
- 字体：1 套中文子集 + 数字；2 个字号
- 图片：无/少量图标
- 动画：简单淡入或状态切换；不做全屏 Lottie
- 数据刷新：按 UI 频率限频，图表/数值不按采样频率刷新
- 目标：先验证最坏状态/切屏/触摸，再上板测

## 8. 验收

- [ ] 3 屏正常/加载/错误/禁用/报警状态
- [ ] 中文/英文/长文本不溢出
- [ ] 触摸目标/焦点/返回通过
- [ ] 目标 LVGL 版本/字体/内存预算通过
- [ ] 显示/触摸上板验证
