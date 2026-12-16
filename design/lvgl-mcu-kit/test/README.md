# v8 组件库组装测试

> 组件视觉展板位于上一级：`components.html`（基础/状态）、`components-data.html`（数据与输入）、`components-controls.html`（控件与反馈）。三者合计覆盖 30 个代码组件。
> 持久化 host smoke test 位于 `mcu-driver-codegen/tests/ui_kit/`（v8/v9 各 30 组件）。

测试环境：LVGL 8.3.11 host 构建，320×240，RGB565，单全屏缓冲 + 软件 flush；没有接真实屏幕或开发板。字体使用 host 的 Montserrat（中文项目请换成裁剪纸库）。

## 测试 1：基础组件组装

- 状态栏 + 卡片 + 读数 + 启动/主题/弹窗按钮 + 弹窗
- 验证按钮回调、弹窗打开、弹窗确认回调
- 验证运行期深/浅主题切换

截图：

- `v8-assembly-dark.png`
- `v8-assembly-light.png`
- `v8-dialog-dark.png`

## 测试 2：控件组件组装

- 开关、滑块、进度条、复选、圆弧
- 验证初值、回调、setter
- 验证运行期深/浅主题切换和复选框 checked 对勾

截图：

- `v8-controls-dark.png`
- `v8-controls-light.png`

## 测试 3：第三批组件组装

- 下拉、加载指示、状态灯、文本输入、列表
- 验证下拉选项/选中项、文本输入、列表点击回调、状态灯开关
- 验证下拉列表展开样式和运行期深/浅主题切换

截图：

- `v8-more-dark.png`
- `v8-more-light.png`
- `v8-dropdown-open.png`

## 测试 4：第四批组件组装

- 滚轮、数值输入、表格、折线图、屏幕键盘
- 验证滚轮/数值取值与 setter、表格单元格/列宽、图表追加值、键盘绑定 textarea 和 READY 回调
- 键盘和文本输入切换深/浅主题

截图：

- `v8-fourth-dark.png`
- `v8-keyboard-dark.png`
- `v8-keyboard-light.png`

## 测试 5：第五批组合组件

- 导航栏、空状态、Toast、加载状态、错误状态
- 验证导航返回/动作回调、空状态按钮、Toast show/hide、错误重试
- 加载/错误状态深/浅主题切换

截图：

- `v8-feedback-dark.png`
- `v8-error-light.png`

## 测试 6：第六批状态与表单组件

- 徽标、横幅、提示气泡、分段选择、数值步进
- 验证 severity 更新、横幅操作回调、分段互斥及回调、步进边界/回调、tooltip show/hide
- 深/浅主题切换

截图：

- `v8-forms-dark.png`
- `v8-forms-light.png`

## v9 host 运行

LVGL 9.6.0 也完成了 320×240 host 运行，而不是只做头文件编译：

- 第一批/第二批：状态栏 + 卡片 + 读数 + 弹窗；开关、滑块、进度、复选、圆弧
- 第三批：下拉、加载指示、状态灯、列表
- 第四批：滚轮、数值输入、表格、折线图、键盘
- 第五批：导航栏、Toast、加载、空状态、错误状态
- 第六批：徽标、横幅、提示气泡、分段选择、数值步进

结果均 PASS，截图包括：

- `v9-first-dark.png`
- `v9-controls-light.png`
- `v9-list-dark.png`
- `v9-fourth-dark.png`
- `v9-keyboard-light.png`
- `v9-feedback-dark.png`
- `v9-error-light.png`
- `v9-forms-dark.png`
- `v9-forms-light.png`

## 截图基线

`baselines/` 保存当前 host/展板基线：

- `baselines/host/`：v8/v9 的 320×240 host 组装截图
- `baselines/board/`：三种组件展板的深/浅截图

新截图与基线比较可用 `mcu-lvgl-ui-design/scripts/compare_ui_screenshots.py`；变化需人工确认，不能只覆盖基线。

## 结论

- LVGL 8.3.11 和 9.6.0 的组件库都通过 host 组装测试；未做真实屏幕/开发板运行。
- 组件由 `lv_btn` / `lv_obj` / `lv_label` / `lv_switch` / `lv_slider` / `lv_bar` / `lv_checkbox` / `lv_arc` / `lv_spinner` / `lv_textarea` / `lv_dropdown` / `lv_list` / `lv_roller` / `lv_spinbox` / `lv_table` / `lv_chart` / `lv_keyboard` 等内置控件及基础对象实现。
- v9.6 的 `lv_list` 已弃用，v9 列表用 `lv_obj` flex 列 + `lv_button` 实现；v8 仍用 `lv_list`。
- v9 的 table/chart API 与 v8 不同；v9 chart 没有 `LV_PART_TICKS`。
- 两个版本的组件代码独立，不混用头文件；生成前仍需用户选择版本。
