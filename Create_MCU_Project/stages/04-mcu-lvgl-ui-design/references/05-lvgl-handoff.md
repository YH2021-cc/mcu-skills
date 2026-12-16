# LVGL 交接与实现边界

> 设计阶段输出可实施规格；最终 C 代码由代码生成阶段完成。两边不要同时拥有 `ui/*.c` 的生成权。

## 1. 代码生成需要拿到的

- `<系统>UI设计文档.md`
- screen cards
- design tokens
- UI model / event / command contract
- asset budget
- LVGL 版本/配置、屏幕分辨率/色深/输入
- 用户已确认的设计责任和未决项

## 2. 建议的 `ui/` 结构

```text
ui/
├── ui_init.c/h
├── ui_router.c/h
├── ui_theme.c/h
├── ui_components/
├── ui_screens/
├── ui_assets/
└── lv_conf.h
```

- LVGL 源码在 `third_party/lvgl/`；`ui/` 只放 UI 代码/资源/配置。
- `ui_init` 负责主题、首屏、输入设备/焦点的 UI 初始化；显示/触摸 BSP 初始化在 BSP 层。
- `ui_router`/屏幕模块管理页面生命周期；屏幕按需创建，必要时删除。
- UI 模块只依赖 app 公开接口/消息和 LVGL；不直接 include BSP/drivers 的内部头。
- 命名建议：屏幕 `ui_screen_<name>_init/update/deinit`；组件 `ui_comp_<name>_create/...`；事件 `UI_EVT_*`/命令 `UI_CMD_*`。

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

## 7. 代码生成阶段要做

- 按 UI 文档实现 `ui/` 代码和资源转换。
- 按 LVGL 版本选择正确 API，不复制其他版本代码。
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
