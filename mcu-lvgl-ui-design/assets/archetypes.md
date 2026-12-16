# LVGL 官方 Demo 参考与设计原型

> LVGL demos 是能力展示和设计参考，不是项目需求清单。不要复制品牌/素材；使用其布局、导航、主题、资源策略作为参考。

| 参考 | 可借鉴 | 适用/注意 |
| --- | --- | --- |
| **Widgets Demo** | 控件覆盖、响应式布局 | 用于能力对照，不是最终视觉风格 |
| **Smart Hub** | 深浅主题、实时数据、图表/布局组合 | 数据要限频；主题/阴影/动画有成本 |
| **Thermostat** | 320×240、无图片、风格驱动的圆角/圆环/仪表 | **低资源 MVP 的优先基准** |
| **Smartwatch** | 圆屏/滑动导航、多屏、分组/懒加载 | 25 屏是压力展示，不是默认范围 |
| **Music Player** | 方形/圆屏/竖屏/横屏/高 DPI 响应式、性能基准 | 选择项目真正需要的分辨率，不盲目全支持 |
| **Printer** | 800×480、图片缩放/颜色调整、菜单 | 需要大内存/Flash 预算；不能照搬到低端 |
| **E-Bike** | Lottie、RTL、多语言、旋转 | 高级特性；先确认性能/内存/输入 |

## 从这些示例提炼的规则

1. **低端先做“少图、少动画、样式驱动”**：Thermostat 示范了不用图片也能做出层次。
2. **主题先行**：Smart Hub 证明深浅主题和数据展示应作为系统设计，不是每屏各写一套颜色。
3. **导航是信息架构问题**：Smartwatch 的多屏/滑动说明需先定主入口、返回和懒加载，不是把所有屏堆进启动。
4. **多分辨率是测试矩阵**：Music Player 的响应式能力提醒我们要选目标尺寸，而不是默认“全尺寸”。
5. **大屏/图片/动画是资源工程**：Printer/E-Bike 提醒先做 RAM/Flash/CPU 预算。
6. **官方 demo 不是行业规范**：每个功能都使用时要做性能/版本/授权评估。

## 推荐 MVP

参考 Thermostat 的低资源思路，先做 320×240、3 屏、无/少图片：

- 主界面（当前值/状态/主操作）
- 设置页（目标值/参数）
- 信息/告警页（错误/报警/确认）

先验证：数据显示、输入、状态、字体、刷新、内存；再扩展到 Smart Hub 的图表/主题、Watch 的圆屏/滑屏、Printer 的大分辨率。

## 参考

- LVGL Demos: https://lvgl.io/demos
- LVGL FAQ: https://lvgl.github.io/open-docs/HTML/9.4/intro/introduction/faq.html
- LVGL Layouts: https://docs.lvgl.io/8.1/layouts/
- LVGL Styles: https://docs.lvgl.io/9.3/details/base-widget/styles/style.html
