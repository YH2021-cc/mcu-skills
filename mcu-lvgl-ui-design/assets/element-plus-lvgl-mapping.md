# Element Plus 2.14.9 → LVGL UI Kit 映射

> 目标：以 Element Plus 官方组件总览为输入，给 LVGL v8/v9 两套独立 UI kit 补齐所有 **不依赖文件系统、图片解码和虚拟化** 的可组合组件。
> 这不是“把网页组件原样搬到 MCU”；每个组件都落到 LVGL 原生对象/样式/事件上，并按 MCU 的对象和 RAM 成本提供基础版。
>
> 事实源：
> - 组件清单：https://element-plus.org/zh-CN/component/overview
> - LVGL 代码：`mcu-driver-codegen/assets/ui_kit/v8`、`v9`
> - 现有设计目录：`mcu-lvgl-ui-design/assets/component-catalog-v8-v9.md`
>
> **实现状态**：除“主题/配置”和“不支持”项外，表中的 53 个新增映射组件已全部落到 v8/v9；host smoke test 现在覆盖 83 个组件（30 原有 + 53 新增），v8 与 v9（LVGL 9.6.0）均通过。

## 状态说明

| 状态 | 含义 |
| --- | --- |
| 复用 | 现有 `ui_comp_*` 已覆盖，保留原 API |
| 新增 | 本次新增 `ui_comp_*` 组件 |
| 主题/配置 | 不是独立控件，由 `ui_theme_*` / token / 项目配置承载 |
| 不支持 | 依赖平台能力（文件系统、图片解码、大规模虚拟化）或不应在通用 MCU kit 里伪造 |

## 1. 基础组件（Basic，12）

| Element Plus | LVGL kit | 状态 | 说明 |
| --- | --- | --- | --- |
| Button | `ui_comp_button` | 复用 | primary/secondary/danger，回调 |
| Border | `ui_theme_style` / border token | 主题/配置 | 不是独立控件；使用卡片/输入/表单样式 |
| Color | `ui_theme_color` / `UI_COLOR_*` | 主题/配置 | 深/浅主题 token |
| Container | `ui_comp_container` | 新增 | 纵向容器；header/body/footer 区域 |
| Icon | `ui_comp_icon` | 新增 | LVGL symbol / 文本字形；不内置图片图标集 |
| Layout | `ui_comp_layout` | 新增 | row/column 网格与间距 |
| Link | `ui_comp_link` | 新增 | 可点击文字；禁用态 |
| Text | `ui_comp_text` | 新增 | 正文/次级/成功/警告/危险文本 |
| Scrollbar | `ui_comp_scrollbar` | 新增 | 自定义滚动指示；不改变 LVGL 原生滚动 |
| Space | `ui_comp_space` | 新增 | 均匀间隔的 flex 容器 |
| Splitter | `ui_comp_splitter` | 新增 | 两栏可拖动分隔；触摸/按键基础版 |
| Typography | `ui_comp_typography` | 新增 | 标题/正文/辅助文本包装 |

## 2. 配置组件（Config，1）

| Element Plus | LVGL kit | 状态 | 说明 |
| --- | --- | --- | --- |
| ConfigProvider | `ui_theme_init` / `ui_theme_set_mode` | 主题/配置 | 主题、字体、颜色由 `ui_theme_fonts_t` 与 `UI_COLOR_*` 承载 |

## 3. 表单组件（Form，25）

| Element Plus | LVGL kit | 状态 | 说明 |
| --- | --- | --- | --- |
| Autocomplete | `ui_comp_autocomplete` | 新增 | 输入 + 候选项列表；候选数据由页面提供 |
| Cascader | `ui_comp_cascader` | 新增 | 分级选择；基础版为逐级列表/路径选择 |
| Checkbox | `ui_comp_checkbox` | 复用 | 单个/组选由 `ui_comp_checkbox_group` 辅助 |
| ColorPickerPanel | `ui_comp_color_picker_panel` | 新增 | `lv_colorwheel` + 色值文本；可独立使用 |
| Color Picker | `ui_comp_color_picker` | 新增 | 面板 + 触发按钮/颜色预览 |
| DatePickerPanel | `ui_comp_date_picker_panel` | 新增 | `lv_calendar`；可独立使用 |
| Date Picker | `ui_comp_date_picker` | 新增 | 日期面板 + 输入触发 |
| DateTimePicker | `ui_comp_datetime_picker` | 新增 | 日期 + 时间；日期/时间分步选择 |
| Form | `ui_comp_form` | 新增 | 表单容器 + 字段注册/布局 |
| Input | `ui_comp_textarea` | 复用 | `one_line = true`；保留现有 API |
| Input Number | `ui_comp_spinbox` | 复用 | 数值输入；保留现有 API |
| Input Tag | `ui_comp_input_tag` | 新增 | 标签输入；标签数组由页面提供 |
| Input OTP | `ui_comp_input_otp` | 新增 | 定长验证码输入；数字/字符校验 |
| Mention | `ui_comp_mention` | 新增 | `@` 提及输入 + 候选列表 |
| Radio | `ui_comp_radio` | 新增 | 单选按钮；组选见 `ui_comp_radio_group` |
| Rate | `ui_comp_rate` | 新增 | 星级评分；触摸/按键基础版 |
| Select | `ui_comp_dropdown` | 复用 | 现有下拉选择；不保证搜索/远程加载 |
| Virtualized Select | — | 不支持 | 依赖大数据集虚拟化；通用 kit 用 `ui_comp_dropdown` 基础版 |
| Slider | `ui_comp_slider` | 复用 | 连续值调节 |
| Switch | `ui_comp_switch` | 复用 | 二值开关 |
| Time Picker | `ui_comp_time_picker` | 新增 | 时/分滚轮；24 小时基础版 |
| Time Select | `ui_comp_time_select` | 新增 | 预设时间列表选择 |
| Transfer | `ui_comp_transfer` | 新增 | 左右列表穿梭；数据源由页面提供 |
| Tree Select | `ui_comp_tree_select` | 新增 | 树选择；基础树 + 选择回调 |
| Upload | — | 不支持 | 需要文件系统/网络/平台文件选择；不伪造上传能力 |

## 4. 数据展示（Data，23）

| Element Plus | LVGL kit | 状态 | 说明 |
| --- | --- | --- | --- |
| Avatar | `ui_comp_avatar` | 新增 | 圆形/方形文字头像；不含图片解码 |
| Badge | `ui_comp_badge` | 复用 | 徽标 |
| Calendar | `ui_comp_calendar` | 新增 | `lv_calendar` 包装；日期回调 |
| Card | `ui_comp_card` | 复用 | 卡片容器 |
| Carousel | `ui_comp_carousel` | 新增 | 左右切换/自动轮播基础版；无图片解码 |
| Collapse | `ui_comp_collapse` | 新增 | 折叠面板；多面板互斥/独立由参数控制 |
| Descriptions | `ui_comp_descriptions` | 新增 | 键值描述列表 |
| Empty | `ui_comp_empty` | 复用 | 空状态 |
| Image | — | 不支持 | 需要图片解码器和资源管理；应用层可直接使用 `lv_img` |
| Infinite Scroll | `ui_comp_infinite_scroll` | 新增 | 滚动到底部回调；数据加载由页面完成 |
| Pagination | `ui_comp_pagination` | 新增 | 页码/上一页/下一页；基础版 |
| Progress | `ui_comp_progress` | 复用 | 进度条 |
| Result | `ui_comp_result` | 新增 | 成功/警告/危险结果页 |
| Skeleton | `ui_comp_skeleton` | 新增 | 占位骨架 |
| Table | `ui_comp_table` | 复用 | 基础表格；大数据量用分页/外部数据源 |
| Table V2 | — | 不支持 | 依赖虚拟化/海量行；基础表格用 `ui_comp_table` |
| Tag | `ui_comp_tag` | 新增 | 标签/状态标签 |
| Timeline | `ui_comp_timeline` | 新增 | 时间线/事件列表 |
| Tour | `ui_comp_tour` | 新增 | 分步引导遮罩；基础版 |
| Tree | `ui_comp_tree` | 新增 | 可展开树节点；数据由页面提供 |
| Tree V2 | — | 不支持 | 依赖虚拟化；基础树用 `ui_comp_tree` |
| Statistic | `ui_comp_metric` | 复用 | 现有指标组件 |
| Segmented | `ui_comp_segmented` | 复用 | 2～4 项互斥分段 |

## 5. 导航（Navigation，9）

| Element Plus | LVGL kit | 状态 | 说明 |
| --- | --- | --- | --- |
| Affix | `ui_comp_affix` | 新增 | 固定到父滚动容器顶部的基础版 |
| Anchor | `ui_comp_anchor` | 新增 | 页内跳转；由页面提供目标对象 |
| Backtop | `ui_comp_backtop` | 新增 | 回到顶部按钮 |
| Breadcrumb | `ui_comp_breadcrumb` | 新增 | 面包屑路径 |
| Dropdown | `ui_comp_dropdown_menu` | 新增 | 下拉菜单（区别于现有 `ui_comp_dropdown` 的 Select 语义） |
| Menu | `ui_comp_menu` | 新增 | 纵向/横向菜单；基础版 |
| Page Header | `ui_comp_navbar` | 复用 | 返回 + 标题 + 动作；页面内容放在导航栏下方 |
| Steps | `ui_comp_steps` | 新增 | 步骤条 |
| Tabs | `ui_comp_tabs` | 新增 | 标签页；内容对象由页面挂载 |

## 6. 反馈（Feedback，10）

| Element Plus | LVGL kit | 状态 | 说明 |
| --- | --- | --- | --- |
| Alert | `ui_comp_banner` | 复用 | 现有提示横幅 |
| Dialog | `ui_comp_dialog` | 复用 | 模态对话框 |
| Drawer | `ui_comp_drawer` | 新增 | 侧边抽屉；基础滑入/遮罩 |
| Loading | `ui_comp_loading` | 复用 | 加载状态 |
| Message | `ui_comp_toast` | 复用 | 现有轻提示 |
| MessageBox | `ui_comp_dialog` | 复用 | 现有模态对话框 |
| Notification | `ui_comp_notification` | 新增 | 通知卡片；封装 toast 能力并保留标题/位置 |
| Popconfirm | `ui_comp_popconfirm` | 新增 | 点击确认气泡；触摸显示/隐藏 |
| Popover | `ui_comp_popover` | 新增 | 浮层容器；触摸显示/隐藏 |
| Tooltip | `ui_comp_tooltip` | 复用 | 手动显示/隐藏 |

## 7. 其他（Others，2）

| Element Plus | LVGL kit | 状态 | 说明 |
| --- | --- | --- | --- |
| Divider | `ui_comp_divider` | 新增 | 水平/垂直分隔线；可带文字 |
| Watermark | `ui_comp_watermark` | 新增 | 背景水印；基础文本阵列 |

## 8. 本次不实现项

| 项 | 原因 |
| --- | --- |
| Border / Color / ConfigProvider | 不是独立控件，已由主题/样式/配置 API 承载 |
| Upload | 需要文件系统、平台文件选择、传输协议；应用层按 BSP/网络实现 |
| Image | 需要图片解码器与资源；应用层直接用 `lv_img` 或图片资源 |
| Virtualized Select / Table V2 / Tree V2 | 真正虚拟化依赖大数据模型、回收和宿主内存策略；基础 Select/Table/Tree 已覆盖 |
| ColorPickerPanel / DatePickerPanel | 作为子面板**实现为独立基础组件**，同时被 ColorPicker / DatePicker 复用 |

## 9. 兼容策略

- 保留现有 30 个组件和 API；新增组件不改变旧行为。
- 现有组件可复用时直接复用；Input 用 `ui_comp_textarea(one_line=true)`，InputNumber 用 `ui_comp_spinbox`，Select 用 `ui_comp_dropdown`，Alert 用 `ui_comp_banner`，Message 用 `ui_comp_toast`，MessageBox 用 `ui_comp_dialog`，Statistic 用 `ui_comp_metric`，PageHeader 用 `ui_comp_navbar`。
- v8 与 v9 各自独立实现，禁止跨版本 include 或混用。
- 新组件全部通过 `ui_theme_*` 取色/取样式，不写死颜色、不按主题分支。
- 每个新组件提供：`init`、`destroy`、核心 `set/get`；能复用 `ui_comp_button` 的按钮交互不重复造按钮。
- 触摸设备上的气泡/提示类组件用点击显示/隐藏，不依赖 hover。

## 10. 验证要求

- 每个版本能编译全部新增组件并运行 host smoke test。
- 至少验证按钮/输入/选择/列表/表格/弹层/导航等高频路径。
- 320×240 与 320×480 目标屏幕的对象数、RAM/Flash 预算按项目实际评估；组件本身不做硬件相关假设。
