# MCU LVGL UI Kit v8

独立 LVGL **8.x** 版本；不要与 `v9/` 混用。生成前必须由用户明确选择 8.x 或 9.x。

## 内容

- `ui_theme`: 深/浅主题、共享 `lv_style_t`、运行期切换
- `ui_comp_button`: primary / secondary / danger；pressed / disabled / focus
- `ui_comp_card`: 卡片容器（可选标题）
- `ui_comp_status_bar`: 状态栏（左/右文本）
- `ui_comp_metric`: 标题 / 大读数 / 单位 / 状态
- `ui_comp_dialog`: 遮罩 + 卡片 + 取消/确认
- `ui_comp_switch`: 开关（LVGL `lv_switch`）
- `ui_comp_slider`: 滑块（LVGL `lv_slider`）
- `ui_comp_progress`: 进度条（LVGL `lv_bar`）
- `ui_comp_checkbox`: 复选（LVGL `lv_checkbox`）
- `ui_comp_arc`: 圆弧读数（LVGL `lv_arc`）
- `ui_comp_spinner`: 加载指示（LVGL `lv_spinner`）
- `ui_comp_textarea`: 文本输入（LVGL `lv_textarea`）
- `ui_comp_dropdown`: 下拉选择（LVGL `lv_dropdown`）
- `ui_comp_list`: 列表（LVGL `lv_list`）
- `ui_comp_led`: 状态灯（LVGL `lv_obj` 圆形样式；非 `lv_led`，以便主题自动切换）
- `ui_comp_roller`: 滚轮选择（LVGL `lv_roller`）
- `ui_comp_spinbox`: 数值输入（LVGL `lv_spinbox`）
- `ui_comp_table`: 表格（LVGL `lv_table`）
- `ui_comp_chart`: 折线图（LVGL `lv_chart`）
- `ui_comp_keyboard`: 屏幕键盘（LVGL `lv_keyboard`，可绑定 textarea）
- `ui_comp_navbar`: 导航栏（`lv_obj` + 按钮/标签）
- `ui_comp_toast`: Toast（`lv_obj` + 标签；手动 show/hide）
- `ui_comp_loading`: 加载状态（spinner + 标签）
- `ui_comp_empty`: 空状态（标题/说明/可选按钮）
- `ui_comp_error`: 错误状态（危险标题/说明/重试按钮）
- `ui_comp_badge`: 状态徽标（neutral/info/warning/danger）
- `ui_comp_banner`: 提示横幅（severity + 可选操作按钮）
- `ui_comp_tooltip`: 提示气泡（手动 show/hide）
- `ui_comp_segmented`: 2～4 项分段选择（互斥状态）
- `ui_comp_stepper`: 数值步进（-/值/+，含边界禁用）
- `ui_kit.h`: 全量统一入口（代码生成必须裁剪为已用组件）

## Element Plus 映射扩展

在原有 30 个组件基础上，按 Element Plus 2.14.9 组件总览补充了 53 个 LVGL 可实现的映射组件（其中 6 个是复用组件的别名）。完整覆盖矩阵和“不支持”项见 [element-plus-lvgl-mapping.md](../../../../mcu-lvgl-ui-design/assets/element-plus-lvgl-mapping.md)。

- 新增组件仍只使用 LVGL 原生对象/样式/事件，不依赖 HTML/CSS、文件系统或图片解码。
- Upload、Image、TableV2、TreeV2、Virtualized Select 等依赖文件系统、图片资源或虚拟化的组件不在通用 kit 中实现。
- v8 与 v9 的 Element Plus 映射组件同名、各自独立实现；使用前仍必须先锁定 LVGL 主版本。
## 使用

1. **代码生成不得整目录复制本库**；先按 `docs/ui/ui-spec.json.components` 复核使用的 `ui_comp_*` 及依赖，只把 `ui_theme.*`、最终集合的 `ui_comp_*.c/h` 复制到 `ui/ui_kit/`，并重新生成只 include 已用组件的裁剪版 `ui_kit.h`。未使用组件不得生成或保留。下面的 `font_small/font_body/font_title/font_large` 是项目裁剪后的字体指针示例，需替换为实际字体。
2. 先初始化 LVGL，再调用 `ui_theme_init()`：

```c
static const ui_theme_fonts_t fonts = {
    .p_small = &font_small,
    .p_body = &font_body,
    .p_title = &font_title,
    .p_large = &font_large,
};

(void)ui_theme_init(UI_THEME_DARK, &fonts);
```

3. 组件句柄由屏幕/页面静态持有，组件内部不额外 `malloc`：

```c
static ui_comp_button_t s_start_button;

ui_comp_button_cfg_t cfg = {
    .p_text = "开始",
    .variant = UI_COMP_BUTTON_PRIMARY,
    .height = 44,
    .cb = on_start_clicked,
    .p_ctx = NULL,
};
(void)ui_comp_button_init(&s_start_button, p_parent, &cfg);
```

4. 运行期切换主题：

```c
(void)ui_theme_set_mode(UI_THEME_LIGHT);
```

`ui_theme_set_mode()` 更新共享样式并通知 LVGL 重新应用；不要销毁/重建屏幕。

## 验证

- 用 LVGL 8.3.11 头文件执行 `gcc -std=c99 -fsyntax-only -Wall -Wextra -Werror`，0 警告。
- 在 320×240 host 显示环境中组装测试：状态栏 + 卡片 + 读数 + 三按钮 + 弹窗；验证按钮回调、弹窗确认回调、运行期深/浅切换。
- 控制件 host 测试：开关、滑块、进度、复选、圆弧；验证初值、回调、setter 和运行期主题切换。
- 第三批 host 测试：下拉、加载指示、文本输入、列表、状态灯；验证选中项、文本、列表回调、LED 开关、下拉展开样式和主题切换。
- 第四批 host 测试：滚轮、数值输入、表格、折线图、键盘；验证取值/setter、表格/单元格、图表追加值、键盘绑定 textarea 和 READY 回调。
- 第五批 host 测试：导航栏、空状态、Toast、加载状态、错误状态；验证按钮回调、Toast show/hide、错误重试回调。
- 第六批 host 测试：徽标、横幅、提示气泡、分段选择、数值步进；验证 severity 更新、横幅操作、分段互斥及回调、步进边界/回调、tooltip show/hide 和主题切换。
- 未做真实屏幕/开发板运行；目标板仍需验证 flush、触摸、内存和帧时间。

## 约束

- `ui_theme_init()` 必须在创建组件前调用。
- 只使用本目录的 v8 实现；不要在同一个 `ui/` 里混合 v9 头文件。
- 组件只依赖 LVGL 和 `err.h`；不访问 BSP/GPIO/DMA/传感器，不写业务规则。
- 颜色通过 `ui_theme` 获取；组件内不要写死颜色，也不要按深/浅主题分支。
- 字体由项目按实际中文/字符集裁剪后传入；本 kit 不生成字库。
- 本 kit 不包含图片/图标资源；图标/位图按项目资源预算接入。
- 状态栏当前只带左/右文本；需要图标时按项目素材添加，不要手写复杂图形。
