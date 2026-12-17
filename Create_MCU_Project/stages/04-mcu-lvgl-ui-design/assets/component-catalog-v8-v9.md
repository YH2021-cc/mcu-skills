# 组件目录与 LVGL v8/v9 映射

> 通用组件目录，不是某个项目的页面清单。设计时从这里选“能满足需求和输入能力的最小组件”，不要把全部组件塞进一屏。
> 代码事实以代码生成阶段 `assets/ui_kit/v8`、`v9` 为准；本目录用于设计阶段做可实现性判断。
> 设计阶段输出实际使用的组件清单；代码生成只复制这些组件及其依赖，未使用组件不得生成。

## 1. 通用版本差异

| 项目 | v8 | v9 |
| --- | --- | --- |
| 按钮创建 | `lv_btn_create` | `lv_button_create` |
| 加载指示 | `lv_spinner_create(parent, time, arc_sweep)` | `lv_spinner_create(parent)` + `lv_spinner_set_anim_params()` |
| 列表 | `lv_list` | v9.6 的 `lv_list` 已弃用；本 kit 用 `lv_obj` flex 列 + `lv_button` |
| 表格 API | `lv_table_set_row_cnt` / `set_col_cnt` / `set_col_width` | `lv_table_set_row_count` / `set_column_count` / `set_column_width` |
| 图表范围 | `lv_chart_set_range` | `lv_chart_set_axis_range` |
| 图表刻度区 | 有 `LV_PART_TICKS` | 无 `LV_PART_TICKS` |
| 滚动/隐藏/可点击 | `lv_obj_add_flag` / `lv_obj_clear_flag` | 优先 `lv_obj_set_scrollable` / `lv_obj_set_hidden` / `lv_obj_set_clickable` |
| 事件发送 | `lv_event_send(obj, code, param)` | `lv_obj_send_event(obj, code, param)`（本 kit 组件内部已适配） |

设计文档不写死这些 API；屏幕卡写控件类型和状态，实现时再按项目锁定的版本映射。

## 2. 组件表

| 组件 | 类型/实现 | 适合的输入 | 状态/能力 | 资源与设计注意 |
| --- | --- | --- | --- | --- |
| `ui_comp_button` | 组合：`lv_btn`/`lv_button` + label | 触摸、编码器、按键 | primary/secondary/danger；pressed/disabled/focused | 最小触摸目标按 DPI/物理尺寸定；不要靠颜色单独表达主次 |
| `ui_comp_card` | `lv_obj` + 可选标题 | 任意 | 容器；标题可选 | 每个卡片都有对象/样式成本；低 RAM 时少用嵌套卡片 |
| `ui_comp_status_bar` | `lv_obj` + 左右 label | 任意 | 左右文本 | 只放状态，不放业务按钮；注意长文本截断 |
| `ui_comp_metric` | `lv_obj` + 多个 label | 任意 | 标题/值/单位/状态 | 主值字号最大；单位/状态要能在小屏保持层次 |
| `ui_comp_dialog` | `lv_obj` 遮罩 + 卡片 + 按钮 | 触摸、编码器、按键 | open/confirm/cancel；模态 | 会抢占焦点；确认/取消都不应丢失；遮罩/阴影有成本 |
| `ui_comp_switch` | `lv_switch` | 触摸、编码器、按键 | on/off；disabled | 适合二值设置；必须有文字/标签辅助，不只靠颜色 |
| `ui_comp_slider` | `lv_slider` | 触摸、编码器、按键 | 值/最小/最大；pressed；disabled | 适合连续调节；编码器要明确旋转是否改值 |
| `ui_comp_progress` | `lv_bar` | 只读为主 | 值/范围；进度 | 适合进度/负载；不承担输入；动画/刷新限频 |
| `ui_comp_checkbox` | `lv_checkbox` | 触摸、编码器、按键 | checked/unchecked；disabled | 适合多选；checked 对勾必须可见 |
| `ui_comp_arc` | `lv_arc` | 触摸为主；可做只读 | 值/范围；弧/手柄 | 主视觉成本比 label+bar 高；小屏注意圆弧与文字空间 |
| `ui_comp_spinner` | v8 `lv_spinner`；v9 同控件新 API | 只读 | 动画/加载 | 持续动画占刷新；静态错误/空状态不要用 spinner 代替 |
| `ui_comp_textarea` | `lv_textarea` | 触摸/键盘；编码器需专项设计 | 占位/长度/单行/密码/聚焦 | 软键盘会遮挡；必须测空、长文本、中文/字符集 |
| `ui_comp_dropdown` | `lv_dropdown` | 触摸、编码器、按键 | 选项/当前项/展开 | 展开列表可能遮挡上下文；选项多时考虑 list/roller |
| `ui_comp_list` | v8 `lv_list`；v9 flex + `lv_button` | 触摸、编码器、按键 | 项/选中/回调/滚动 | v9 不用弃用 API；项多要算滚动/对象 RAM |
| `ui_comp_led` | `lv_obj` 圆形样式 | 只读 | on/off | 状态灯不能作为唯一信息；颜色需配文字/图标 |
| `ui_comp_roller` | `lv_roller` | 触摸/编码器/按键 | 选项/当前项 | 适合轮选；可见行数和字体大小要算高度 |
| `ui_comp_spinbox` | `lv_spinbox` | 触摸/键盘/按键 | 值/范围/小数/步长 | 输入校验和边界；注意软键盘/小数点 |
| `ui_comp_table` | `lv_table` | 触摸/Focus/滚动 | 行/列/单元格/列宽 | 单元格文本与行数占 RAM；列宽必须按目标屏幕计算 |
| `ui_comp_chart` | `lv_chart` | 只读/触摸交互按需 | 系列/点/轴范围/追加值 | 点数、刷新频率、图表缓存是 RAM/CPU 风险；不要直接按采样率刷新 |
| `ui_comp_keyboard` | `lv_keyboard` | 触摸/物理键盘 | 大小写/数字/绑定 textarea/READY | 键盘字体和布局是 Flash/RAM 成本；必须测遮挡 |
| `ui_comp_navbar` | `lv_obj` + 2 个按钮 + 标题 | 触摸、编码器、按键 | 返回/动作回调；无图 | 不使用图片图标；标题/动作文字由项目语言裁剪 |
| `ui_comp_toast` | `lv_obj` + label | 任意 | 手动 show/hide | 不自动计时；自动消失由页面定时器/事件层控制 |
| `ui_comp_loading` | spinner + label | 任意 | 加载/无回调 | 不阻塞；加载时仍要有可取消/超时策略（由状态机定） |
| `ui_comp_empty` | `lv_obj` + label + 可选按钮 | 任意 | 空状态/动作 | 标题、说明、动作文案都由项目提供；不要写死业务文案 |
| `ui_comp_error` | `lv_obj` + 危险标题 + 重试 | 任意 | 错误/重试 | 重试是主操作；要避免无限重试/无原因错误 |
| `ui_comp_badge` | `lv_obj` + label | 任意 | neutral/info/warning/danger | 小徽标；severity 不是业务状态机；文字必须可读 |
| `ui_comp_banner` | `lv_obj` + label + 可选按钮 | 任意 | severity/动作/文本 | 横幅可占一行/多行；有按钮时算高度（默认 48） |
| `ui_comp_tooltip` | `lv_obj` + label | 触摸/编码器/按键按需 | 手动 show/hide | 触摸设备不要依赖 hover；提示不能承载唯一关键信息 |
| `ui_comp_segmented` | `lv_obj` + 2～4 按钮 | 触摸、编码器、按键 | 互斥选中/回调 | 只适合 2～4 项；多选项用 dropdown/list/roller |
| `ui_comp_stepper` | 2 个按钮 + label | 触摸/按键 | 值/范围/步长/回调/边界禁用 | 按钮要有明确可触尺寸；长按连发需项目决定 |

## 3. 选型规则

1. 能用已有组件组合，不重复造原生控件。
2. 主操作超过 1 个时，先确认信息架构；不要用更多组件掩盖结构问题。
3. 每个屏幕都要能映射到屏幕模式（见 `references/08-screen-patterns.md`）。
4. 低 RAM/Flash 优先选择 label/bar/list 等简单组合；圆弧、图表、表格、键盘、阴影按预算使用。
5. 触摸/编码器/按键：没有对应输入路径的控件不能作为唯一操作方式。
6. 不用组件名当业务文案；文案、数据、事件由项目技能/应用层提供。
7. 方向、主题、组件样式只能在 token 层变化，不在组件里写死颜色或 `if (theme)` 分支。

## 4. Element Plus 映射扩展

除上表的 30 个通用组件外，还按 Element Plus 2.14.9 组件总览补充了 53 个 LVGL 可实现的映射组件（v8/v9 各一套；其中 6 个为复用组件的别名）。

- 完整覆盖矩阵、复用关系和“不支持”项：`element-plus-lvgl-mapping.md`
- 新增范围覆盖基础、表单、数据、导航、反馈和其他类；upload、image、table-v2、tree-v2、virtualized-select 等依赖文件系统、图片解码或虚拟化的组件不实现。
- 这些是 Element Plus 组件清单到 LVGL 的映射，不是要求每个页面把 83 个组件全部放进去；页面仍按需求和输入能力选择最小集合。
- 新组件保留 `init` / `destroy` / 核心 setter/getter/callback；不保证复刻 Element Plus 的全部交互细节。

## 5. 尚未覆盖的原生 LVGL 控件

以下不是“必须添加”，只在项目需求明确出现时评估：

- `tabview` / `tileview`：多标签/多页容器
- `window`：标题栏容器
- `colorwheel`：颜色选择（当前 ColorPicker 使用 RGB 滑块，不依赖 `lv_colorwheel`）
- `msgbox`：与 `dialog` 功能重叠，优先使用现有 `ui_comp_dialog`

增加前先确认：目标 MCU 的 RAM/Flash、输入方式、实际页面需求，以及是否需要同时维护 v8/v9 两套实现。
