# 视觉 A/B：当前组件组装 vs Oil UI 方向

只比较 **320×240 主页**的视觉方向，不比较完整功能。当前基线是 v8 host 测试的浅/深色截图；Oil UI 方向是 `design/lvgl-mcu-kit/oil-direction.html`，只做一个主方向。

## 对比图

浅色：

![浅色 A/B](../design/lvgl-mcu-kit/test/oil-ui-ab.png)

深色：

![深色 A/B](../design/lvgl-mcu-kit/test/oil-ui-ab-dark.png)

方向稿：

- `design/lvgl-mcu-kit/oil-direction.html`
- `design/lvgl-mcu-kit/oil-direction-light.png`
- `design/lvgl-mcu-kit/oil-direction-dark.png`

## 观察

| 维度 | 当前 kit 画面 | Oil UI 方向 |
| --- | --- | --- |
| 主角 | 卡片里的 25.4°C | 单个 270° 圆弧里的 24.8°C |
| 焦点数量 | 卡片 + 三个按钮 | 圆弧 + 一个主按钮 |
| 信息密度 | 更高，像完整功能页 | 更低，像远看仪表 |
| 操作 | Start / Dark / Alert | START / SET |
| 可用性 | 主题/告警入口直接可见 | 设置/告警需要二级页 |
| LVGL 实现 | 现有 25 个组件可直接拼 | `lv_arc` + 标签 + 2 个按钮 |
| 暗/浅主题 | 完整 | 完整，由 token 切换 |

## 判断

- Oil UI 方向的**单焦点、少控件**更适合 320×240 的墙面设备主页；当前 kit 画面更适合用于组件演示/调试，功能入口更多。
- 这不是“谁绝对更好”：Oil UI 方向少了主题切换和告警入口，功能并不等价；如果采用，应把设置/告警移到第二屏，主页只保留温度、模式和开始。
- 方向稿的圆弧、数字、单位、状态和按钮都能用 LVGL 的 `ui_comp_arc`、标签、按钮实现；没有图片或 Web 特效。
- 方向稿暴露了一个待打磨点：状态行离底部按钮略近；正式采用前需要调整间距。
- 本次不改正式组件库；把“暖瓷表盘”作为**主页候选方向**保留。若采用，只替换主页布局，不替换整套 token/组件。

## 结论

- Oil UI 的方法有效：先写方向卡，再做一屏代表屏，比直接堆卡片更容易发现“一屏一个主角”。
- 保留现有组件库、深/浅 token、硬件/性能约束和 v8/v9 代码；只吸收“主页单焦点”的布局方向。
- 下一步若采用：把 `ui_comp_arc` 接到主页，形成 3 屏中的主页候选，再按 320×240 做中文/字体/内存检查。
