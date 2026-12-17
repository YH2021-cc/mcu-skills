# LVGL 交接与实现边界

> 设计阶段输出可实施规格；最终 C 代码由代码生成阶段完成。两边不要同时拥有 `ui/*.c` 的生成权。

## 1. 代码生成需要拿到的

- `<系统>UI设计文档.md`
- screen cards
- design tokens
- constraint trace / 输入焦点矩阵
- font subset plan / 截图基线
- UI model / event / command contract
- 组件使用清单：组件 ID（`ui_comp_<id>`）、使用屏幕、依赖组件；只列实际使用组件
- `docs/ui/ui-spec.json`：机器可读单一事实源（屏幕、组件、依赖、事件、数据绑定）
- asset budget
- LVGL 版本/配置、屏幕分辨率/色深/输入
- 用户已确认的设计责任和未决项

## 2. 建议的 `ui/` 结构

```text
ui/
├── generated/
│   ├── ui_init.c/h
│   ├── ui_manifest.json
│   ├── ui_events.c/h
│   ├── ui_widgets.c/h
│   ├── ui_screens/
│   ├── ui_assets/
│   └── ...
├── custom/
├── ui_kit/              # 仅使用组件（含依赖）+ 主题 + 裁剪入口头
└── lv_conf.h
```

- LVGL 源码在 `middleware/lvgl/`；`ui/` 只放 UI 代码/资源/配置。
- 代码生成阶段按 `generated/` + `custom/` 生成/落地；设计阶段只给屏幕卡、ID、事件契约、组件使用清单和 `ui-spec.json`。
- `ui-spec.json.components` 决定 `ui/ui_kit/` 的内容：代码生成只复制清单中的组件及依赖，未使用组件不得生成；`ui_manifest.json` 由它派生，不手工另写。
- `ui_init` 负责主题、首屏、输入设备/焦点的 UI 初始化；显示/触摸 BSP 初始化在 BSP 层。
- 屏幕模块管理页面生命周期；屏幕按需创建，必要时删除。
- UI 模块只依赖 app 公开接口/消息和 LVGL；不直接 include BSP/drivers 的内部头。
- 命名建议：屏幕 `ui_screen_<name>_create/destroy/update`；组件 `ui_comp_<name>_create/...`；事件 `ui_event_<screen>_<widget>_<event>`；命令/事件 ID `UI_EVT_*`/`UI_CMD_*`。

## 3. UI 数据绑定

- app 提供/发布 UI model；UI 显示，不复制业务规则。
- 刷新频率由设计规定；高频数据先限频/聚合。
- 异步更新通过队列/消息/单 UI 任务；不要在 ISR/其他任务调用 LVGL。
- UI 回调只发送事件/命令；不直接改 app 状态/硬件。
- 错误/离线/过期状态需要明确显示；不要让 UI 静默显示旧值。

## 4. LVGL 版本矩阵

必须按项目锁定版本：

- 8.x 和 9.x 的显示驱动/flush、显示缓冲、图片描述符、样式/控件 API 有差异。
- 例如 8.x 常见 `lv_disp_flush_ready()`；9.x 为 `lv_display_flush_ready(disp)`（以所锁版本文档为准）。
- 设计文档不要写死某一版 API；`lvgl-version-matrix.md` 记录差异，代码生成选择对应实现。
- `lv_conf.h` 的 `LV_USE_*` 要覆盖设计用到的控件/图表/字体/动画；不用的功能可关闭以省资源。

## 5. 焦点和输入

- 触摸：目标区域、边距、gesture 冲突。
- 编码器/按键：用 LVGL group/focus 机制设计焦点顺序，每个屏幕有返回策略。
- 软键盘/textarea：键盘不能遮住输入框；中文输入能力提前评估。
- 焦点样式必须可见；disabled 不可触发。
- 输入去抖/长按等属于 BSP/app 责任，UI 不重复实现业务计时。

## 6. 资源与显示

- 字体：裁剪字符集、减少字号、检查缺字。
- 图片：按目标分辨率/色深转换；能用形状/图标字体就不要大图。
- 9-slice/圆角/边框/阴影设计要符合目标版本/资源预算。
- 动画：按目标性能选择简单动画/Lottie；不要默认全屏动画。
- 显示缓冲/刷新/DMA 由 BSP/代码生成实现；UI 设计只写预算和假设。

## 7. 双主题实现

- 组件库默认支持深色/浅色：所有颜色由 `ui_theme`/token 提供；组件代码不写死颜色、不写 `if (theme == dark)`。
- 两套主题共享语义 token 名；切换主题时同时更新背景/表面/文本/边框/状态色/焦点色。
- 主题切换由统一 `ui_theme_set_mode()` 处理；不要每个屏幕各自改色。具体是更新 `lv_style_t`、重建主题还是重应用样式，按 LVGL 版本实现。
- 切换后要验证：按钮状态、焦点、告警/状态灯、图表、弹窗/遮罩；不能只换背景。
- 主题切换与屏幕切换/状态机相互独立；不要因为换主题改变业务状态、焦点顺序或报警级别。
- 若只支持单主题，必须在约定书写明；组件接口仍用 token，不写死颜色。

## 8. 代码生成阶段要做

- 按 UI 文档实现 `ui/` 代码和资源转换。
- 按 LVGL 版本选择正确 API，不复制其他版本代码。
- 代码生成前用户必须先选 8.x 或 9.x；选中后使用代码生成技能的 `assets/ui_kit/v8` 或 `assets/ui_kit/v9`，两套独立，不混用。设计阶段已锁定时直接沿用，不重复问。
- 组件库默认同时支持深色/浅色，运行期用 `ui_theme_set_mode()` 切换；屏幕设计不写成 `if (dark)` 分支。
- 跑 `check_layers`：UI 不直接访问 HAL/GPIO/DMA/BSP。
- 做 PC/目标板预览、长文本/中文/深浅主题/错误状态/输入焦点验证。
- 把无法实现/超预算项退回 UI 设计或硬件选型，不静默改设计。

## 8. 完成判定

- [ ] UI 设计文档/屏幕卡/tokens/事件契约/资源预算齐全
- [ ] LVGL 版本明确；不混用 8/9 API
- [ ] `ui/` 代码结构、屏幕/组件/事件命名已约定
- [ ] UI 只调用 app；单 UI 任务；ISR 不操作 LVGL
- [ ] 字体/图片/动画/显示缓冲预算确认
- [ ] 数据更新频率/状态/错误路径明确
- [ ] 代码生成能按规格实现，不重复设计
