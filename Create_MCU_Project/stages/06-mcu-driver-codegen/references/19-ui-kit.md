# UI 组件库与版本选择

> 用于 GUI 项目代码生成阶段。组件库代码在 `assets/ui_kit/v8/` 和 `assets/ui_kit/v9/`，两套独立，禁止混用。

## 1. 生成前必须让用户选择 LVGL 主版本

- 先生成 UI 代码/组件前，**明确问用户**：使用 LVGL 8.x 还是 9.x。
- 如果 UI 设计文档已经锁定具体版本，直接沿用，不重复问；但不能根据“常见版本”替用户默认。
- 用户未选择版本时，不要生成 `ui/` 代码；停在版本选择。
- 8.x 用 `assets/ui_kit/v8/`；9.x 用 `assets/ui_kit/v9/`。
- 两份代码不是同一份代码里的 `#if` 分支，也不要互相 include；用户选哪套就只复制哪套。
- 组件库只是 UI 实现模板，仍以 UI 设计文档的屏幕规格、token、事件契约和资源预算为准。
- **组件代码只生成实际使用的组件；未使用组件不得复制、引入或生成。** 选择流程见 `references/13-gui.md` 的 4.1。

## 2. 复制与接入

- **不要整目录复制** `assets/ui_kit/v8/` 或 `assets/ui_kit/v9/`。
- 以 `docs/ui/ui-spec.json.components` 为唯一直接使用清单；先复核这些组件头中的 `#include "ui_comp_<dep>.h"` 依赖闭包，再写入 `ui_manifest.json.components`。不要从“整个 UI Kit”或模板目录反推使用集合。
- 只把以下文件复制到 `ui/ui_kit/`：
  - `ui_theme.c/h`
  - 最终集合中的 `ui_comp_<id>.c/h`
- `ui/ui_kit/ui_kit.h` 必须按最终集合**重新生成**，只 include `ui_theme.h` 和最终集合的组件头；不得直接复制全量 `ui_kit.h`。
- 重新生成时，删除 `ui/ui_kit/` 中已不在最终集合里的 `ui_comp_*`；不能保留未使用组件。最终判定：`ui_comp_*` 文件集合 == `ui_manifest.json.components`（另加主题与裁剪入口头）。
- 生成代码只 include 实际使用的组件头，或 include 裁剪后的 `ui_kit.h`；不要假定未使用组件也存在。
- 在 `ui/generated/ui_init.c` 中、创建屏幕之前初始化主题：

```c
static const ui_theme_fonts_t fonts = {
    .p_small = &font_small,
    .p_body = &font_body,
    .p_title = &font_title,
    .p_large = &font_large,
};

(void)ui_theme_init(UI_THEME_DARK, &fonts);
```

- `ui_theme_init()` 必须在 `lv_init()` 之后、创建组件之前调用。
- 字体由项目裁剪并提供；不要使用完整的思源/中文字库作为默认。
- 组件句柄由屏幕/页面静态持有；组件内部不额外 `malloc`。
- 组件库只依赖 LVGL 和 `common/err.h`，不访问 app/BSP/GPIO/DMA。

## 3. 主题与运行期切换

- 组件库默认支持深色/浅色，颜色来自 `ui_theme` 的语义 token。
- 运行期切换：

```c
(void)ui_theme_set_mode(UI_THEME_LIGHT);
```

- 切换后共享 `lv_style_t` 会更新并通知 LVGL；不要销毁/重建屏幕。
- 组件里不要写 `if (theme == dark)`，也不要写死颜色。
- 深/浅主题都必须检查文本对比度、焦点、禁用、告警和图表状态。
- 如果 UI 设计约定只要单主题，仍保留主题接口，不能把颜色散落到组件里。

## 4. 组件批次

### 4.1 第一批

- `ui_comp_button`：primary / secondary / danger；pressed / disabled / focus。
- `ui_comp_card`：容器，可选标题。
- `ui_comp_status_bar`：左右文本状态栏。
- `ui_comp_metric`：标题、大读数、单位、状态；支持 normal/warning/danger 状态色。
- `ui_comp_dialog`：遮罩、卡片、取消/确认、动作回调。
- 图标/位图不内置于 kit；按项目资源和 Flash 预算接入。

### 4.2 第二批（均为 LVGL 内置控件）

| 组件 | LVGL 控件 | 说明 |
| --- | --- | --- |
| `ui_comp_switch` | `lv_switch` | 开关；checked 位置 + 主色区分状态 |
| `ui_comp_slider` | `lv_slider` | 0–100 或自定义范围；回调 `VALUE_CHANGED` |
| `ui_comp_progress` | `lv_bar` | 只读进度/电量/百分比 |
| `ui_comp_checkbox` | `lv_checkbox` | 复选；checked 有对勾符号，不只靠颜色 |
| `ui_comp_arc` | `lv_arc` | 270° 圆弧读数；中心可放 `ui_comp_arc_set_text` |

- 这些控件不改变 LVGL 的点击、焦点、编码器语义；样式通过 `ui_theme` 注入。
- 开关/滑块/复选框回调只上报变化，不直接写业务状态。
- 弧形/进度条/滑块范围必须在调用前校验 `min < max`。
- 新增组件必须继续用 LVGL 内置控件实现；不要用大量自绘替代标准控件。

### 4.3 第三批

| 组件 | LVGL 实现 | 说明 |
| --- | --- | --- |
| `ui_comp_spinner` | `lv_spinner` | v8 创建时传 time/弧长；v9 用 `lv_spinner_set_anim_params` |
| `ui_comp_textarea` | `lv_textarea` | 单行/多行、占位符、密码、最大长度、`VALUE_CHANGED` |
| `ui_comp_dropdown` | `lv_dropdown` | 选项/选中项、下拉列表 theme 样式、`VALUE_CHANGED` |
| `ui_comp_list` | v8 `lv_list`；v9 flex column + `lv_button` | v9.6 已弃用 `lv_list`，不能照抄 v8 实现 |
| `ui_comp_led` | `lv_obj` 圆形 + theme styles | 用 lv_obj 是因为 `lv_led` 的颜色是对象字段，不随 `lv_style_t` 切换；仍由 LVGL 基础对象实现 |

- v8 和 v9 的 spinner 创建 API、list 实现必须不同；不要复制同一段代码后只改版本号。
- Dropdown 打开列表时要能继承/应用主题样式；本 kit 初始化时先创建并关闭一次列表以挂样式，避免首次打开时仍是默认外观。
- Textarea 暂不内置键盘；键盘应作为单独组件，按 UI 设计需要再接入。
- 所有组件只使用 LVGL 原生控件/基础对象与 theme 样式，不依赖 HTML/CSS 或图片模拟。

- 图标/位图不内置于 kit；按项目资源和 Flash 预算接入。

### 4.4 第四批

| 组件 | LVGL 实现 | 说明 |
| --- | --- | --- |
| `ui_comp_roller` | `lv_roller` | 滚轮选择；选中项/回调；v8/v9 `set_selected` 参数宽度不同 |
| `ui_comp_spinbox` | `lv_spinbox` | 数值输入；范围/步长/位数/分隔符；`VALUE_CHANGED` |
| `ui_comp_table` | `lv_table` | 表格；行列数、单元格、列宽；v8/v9 设置行列/列宽 API 名称不同 |
| `ui_comp_chart` | `lv_chart` | 单 series 折线图；v8 用 `lv_chart_set_range`，v9 用 `lv_chart_set_axis_range`；v9 无 `LV_PART_TICKS` |
| `ui_comp_keyboard` | `lv_keyboard` | 屏幕键盘；可绑定 textarea；READY/CANCEL 回调 |

- 第四批仍保持 v8/v9 独立：table、chart 的 v9 差异已单独处理；不要跨版本复制。
- Keyboard 只是键盘控件，不自动创建/销毁 textarea；由屏幕拥有并绑定。
- Chart 目前只有单 series、折线模式；多 series/柱状/散点后续再扩展。
- 表格列宽默认可能按内部策略分配；需要时调用 `ui_comp_table_set_col_width()`，不要依赖“看起来能放下”。

### 4.5 第五批（组合组件）

| 组件 | LVGL 实现 | 说明 |
| --- | --- | --- |
| `ui_comp_navbar` | `lv_obj` + 两个 `ui_comp_button` + 标签 | 返回、标题、可选动作；不用图片/自定义绘制 |
| `ui_comp_toast` | `lv_obj` + 标签 | 手动 `show/hide`，不自动计时 |
| `ui_comp_loading` | `ui_comp_spinner` + 标签 | 加载状态组合 |
| `ui_comp_empty` | `lv_obj` + 标签 + 可选按钮 | 空状态；标题/说明/动作 |
| `ui_comp_error` | `lv_obj` + 危险标题 + 重试按钮 | 错误状态 |

- 第五批不是新造控件：全部由 LVGL 基础对象和已有组件组合，仍可在 LVGL 中实现。
- Toast 不自动隐藏；需要自动消失时由页面定时器/UI 事件层调用 `ui_comp_toast_hide()`，不要塞进组件内部阻塞。
- Navbar 不使用图片图标；返回文字由配置传入，便于中文字库/符号字库裁剪。
- Empty/Error 的标题/说明/按钮文案都由调用方传入；组件不写业务文案。

### 4.6 第六批（表单与状态组合）

| 组件 | LVGL 实现 | 说明 |
| --- | --- | --- |
| `ui_comp_badge` | `lv_obj` + 标签 | 状态徽标；neutral/info/warning/danger |
| `ui_comp_banner` | `lv_obj` + 标签 + 可选 `ui_comp_button` | 横幅提示；border severity；可带操作 |
| `ui_comp_tooltip` | `lv_obj` + 标签 | 提示气泡；手动 show/hide |
| `ui_comp_segmented` | `lv_obj` + `lv_btn`/`lv_button` + 标签 | 2～4 项互斥选择；set_selected |
| `ui_comp_stepper` | `ui_comp_button` ×2 + 标签 | 数值步进；边界禁用和回调 |

- 第六批仍是 LVGL 基础对象/已有按钮的组合，不引入新控件。
- `badge` 与 `banner` 的 severity 只用 token 样式；不在组件里写死颜色。
- `segmented` 的选中态用 `LV_STATE_CHECKED`；v8 用 `lv_btn_create`，v9 用 `lv_button_create`。
- `tooltip` 不做自动计时；需要时由页面/UI 事件层控制 show/hide。
- v8/v9 两版均已做目标板验证。

## 5. 约束

- 只选一版：v8 或 v9；不要混用两套头文件。
- 构建集成：只把最终子集复制到 `ui/ui_kit/` 后，CMake 模板会自动收集 `ui/ui_kit/*.c`、`ui/generated/*.c`、`ui/generated/ui_screens/*.c`、`ui/custom/*.c` 和 `middleware/lvgl/src/**/*.c` 并加入 include；Keil 工程必须按 `keil-setup-template.md` 建立对应分组和 include 路径。**未使用组件不得进入构建清单**。不要只复制源文件不加入构建。
- 生成后必须核对：`ui/ui_kit/` 没有未使用的 `ui_comp_*`；`ui_kit.h` 没有未使用的 include；`ui_manifest.json.components` 与实际文件一致。
- 组件不写业务逻辑；事件通过回调交给 app/UI 事件层。
- 组件不直接读传感器/GPIO/DMA/寄存器。
- 不在组件中创建线程/定时器；统一由 UI 任务/主循环调度。
- `lv_obj_report_style_change()` 的性能/时序要按目标 MCU 版本验证；主题切换不要放在 ISR。
- 组件布局按项目 UI 设计的实际目标屏幕尺寸验证；不要为了“通用”放大按钮/字体，也不要默认只有 320×240。
- 生成后更新构建文件并做至少一次双主题、按钮状态、弹窗回调、焦点/禁用/读数更新的验证。

### 4.7 Element Plus 映射扩展

- 在原有 30 个组件上，按 Element Plus 2.14.9 组件总览补充了 53 个 LVGL 可实现的映射组件；完整覆盖矩阵见 `mcu-lvgl-ui-design/assets/element-plus-lvgl-mapping.md`。
- 现有组件能复用时直接复用，例如 Input 用 `ui_comp_textarea`、Select 用 `ui_comp_dropdown`、Alert 用 `ui_comp_banner`、Message 用 `ui_comp_toast`。
- v8/v9 两套独立实现；新增组件只使用 LVGL 原生对象、样式和事件。
- Upload、Image、TableV2、TreeV2、Virtualized Select 依赖文件系统、图片资源和虚拟化，不在通用 kit 中实现；应用层按 BSP/资源模型自行扩展。
- 新组件不保证完整复刻 Element Plus 的全部交互，但保留核心 API（init/destroy/setter/getter/callback）。

## 6. 参考

- `references/13-gui.md`：GUI 边界、线程、flush、资源。
- `04-mcu-lvgl-ui-design`：屏幕卡、token、状态和事件契约。
- `assets/ui_kit/v8/README.md`、`assets/ui_kit/v9/README.md`：各版本用法。
