# Oil UI 影子实验

目的：用 oil-ui 的设计方法跑一遍 320×240 温控器 brief，只评估方法是否值得迁移到 `mcu-lvgl-ui-design`，不替换现有组件库、不修改最终 UI 代码。

## 实验输入

- 现有基线：`design/lvgl-mcu-kit/` 的组件展板、深浅主题，以及 v8/v9 host 组件测试
- 参考方法：oil-oil/oil-ui 的 SKILL、light-path、direction、review、DESIGN.md 治理思路
- 试运行 brief：[brief.md](brief.md)
- 方法输出：[oil-ui-direction-card.md](oil-ui-direction-card.md)
- 对比结论：[comparison.md](comparison.md)
- 视觉 A/B：[visual-ab.md](visual-ab.md)
- 方向稿：`design/lvgl-mcu-kit/oil-direction.html`

## 结论摘要

oil-ui 值得迁移的是“方法”，不是它的 Web 实现假设：

- 默认一个清晰方向；需要时再给 2～3 个低成本方向
- 先写六行方向卡，再进入屏幕高保真
- 一张代表性屏幕完成后做独立只读评审
- 文档冲突显式列出，选择唯一来源，不静默合并
- 小改动、存量 UI 优化、纯评审走轻量路径

不迁移：

- 390px 手机/1280px 桌面响应式假设
- 以图片、3D、Web 动效为主的首屏
- 只用浏览器截图代替 LVGL/目标板验证
- 为了“多看几个方向”而先做多套完整高保真

本实验没有写新 HTML、没有运行 oil-ui 的浏览器生成器；用当前带硬件约束的 320×240 设计基线做方法级 A/B。
