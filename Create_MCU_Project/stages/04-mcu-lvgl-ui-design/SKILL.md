---
name: mcu-lvgl-ui-design
description: 为 MCU 项目做 LVGL 界面设计：在需求、硬件选型、功能拆解之后，确认显示/输入/内存/LVGL 版本约束，输出信息架构、视觉系统、屏幕规格、数据/事件契约、资源与性能预算，并交接给硬件搭建和代码生成。只做 UI 设计与交接，不替代代码生成；无 GUI 时跳过。
disable: false
disable-model-invocation: false
---

# MCU LVGL UI 设计

## 0. 定位与边界

本 skill 位于：

```text
需求分析 → 硬件选型 → 功能拆解 → UI 设计 → 硬件搭建 → 代码生成
```

只对**需要 GUI**的项目执行；无 GUI 时停止，不生成 `ui/`、不选 LVGL。

输入来源：

- 需求文档：产品功能、用户场景、显示/交互需求、语言、体积/功耗
- 硬件选型：MCU 型号/内核/主频、显示控制器/GPU/DMA、RAM/Flash/外部存储、显示与触摸/输入器件
- 功能拆解：模块、数据、状态、事件、接口契约
- 用户提供的 UI 设计/截图/交互说明，或“由 AI 根据需求设计”

本 skill 产出**可实施的 UI 设计规格和交接包**，不直接生成最终 `ui/*.c`。最终 LVGL 代码由代码生成阶段负责；如果使用 LVGL 可视化工具直接导出代码，导出物作为设计输入，由代码生成阶段集成和审查。

### 0.1 任务分流

不要对小改动机械地跑完整流程：

| 任务 | 走法 |
| --- | --- |
| 新项目、方向不明确、要重新设计 | 完整流程：约束 → 信息架构 → 方向 → 屏幕卡/组件 → 交接 |
| 已有 `docs/ui/`，只改一屏/添加状态 | 轻量路径：先读现有屏幕卡/token/组件，复用确认过的方向，不重做整套信息架构 |
| 只改文案、数量、某个控件或样式微调 | 直接改受影响设计/token；看目标分辨率和相邻状态，不需要重新发散方向 |
| 只做评审、要求不改文件 | 只读评审：看截图 + 屏幕卡/token，交问题清单，不进入修正循环 |
| 存量项目 UI 改造 | 先盘点现有 tokens/组件/流程，保留品牌资产与业务逻辑，从共享源头改 |

MCU 可行性门槛在所有路径都保留：任何模式都不能跳过显示/输入/内存/LVGL 版本确认。完整路径的方向/屏幕确认门只用于新设计和方向不明的任务。

## 1. 前置确认（按顺序）

### 1.1 先确认 MCU/显示/输入约束

缺失时停止并回到硬件选型；不要凭空假设。

- MCU 能力：
  - 型号/内核/主频；内部 Flash/RAM、外部 RAM/Flash、总线/缓存
  - 显示控制器/接口（SPI/RGB/LTDC/MIPI/并行等）、最大分辨率/像素时钟
  - 是否有 GPU/DMA2D、可用 DMA 通道、显示缓冲可放内部还是外部
  - 可用堆/栈、RTOS 任务、刷新中断/DMA 负载
- 显示：
  - 分辨率、横/竖屏、圆形/方形
  - 面板类型（LCD/OLED/e-paper/其他）
  - 颜色格式/色深（如 RGB565/RGB888/单色）
  - 物理尺寸/DPI、可视角度
  - 显示接口（SPI/RGB/MIPI/并行等）和刷新方式
- 输入：
  - 触摸（电容/电阻、单点/多点）
  - 按键、编码器、键盘、旋钮、物理返回键
  - 是否需要软键盘、中文输入/拼音输入
- 内存/性能：
  - RAM/Flash、外部 RAM/Flash
  - 显示缓冲策略、是否需要 DMA/GPU
  - 目标帧率/最大帧时间、数据刷新率
- **MCU 可行性门槛**：在定高保真前，先确认分辨率/色深/显示缓冲/资源/帧时间在目标 MCU 上可实现；不满足时降分辨率/色深/刷新/动画，或回退硬件选型，不要“设计漂亮但跑不动”。
- 记录显示/输入能力探测结果；不要把“屏幕分辨率”当成唯一的显示能力，**输入方式必须一起确认**。
- 把需求/硬件/性能/输入约束填入 `assets/ui-constraint-trace-template.md`；后续每个页面/控件都要引用来源 ID，不能从产品刻板印象补设计。

### 1.2 再确认 LVGL 与 UI 来源

- **必须让用户选择 LVGL 主版本：8.x 或 9.x**。8.x/9.x 不混用 API；用户没选时不要开始 UI 设计，不允许按“常见版本”替用户默认。
- 8.x/9.x 两套组件库独立存在（位于**代码生成阶段 skill** 的 `assets/ui_kit/v8`、`v9`，不是本设计 skill 的相对资源），设计 token/屏幕卡不写死版本 API；但屏幕涉及的具体控件/动画要能映射到所选版本。
- LVGL 精确版本（含补丁版本，如 8.3.11 / 9.6.0）以项目锁定为准；记录来源/License、是否已集成、`lv_conf.h` 在哪里。
- UI 来源：
  - 用户提供设计：按截图/设计稿/交互说明；只做可行性修正，不擅自改视觉风格。
  - 根据需求设计：默认先给 **1 个主方向**，确认后再做高保真；用户要求比较时，再给 2～3 个低成本方向（先不展开完整三屏）。
- 是否已有 `docs/ui/` 或 UI 设计文档；已有则复用并检查，不重复设计。
- 输入能力、焦点和按键职责的细化使用 `assets/input-focus-matrix-template.md`；输入设备名称/数量必须来自硬件选型。

### 1.3 确认项目规模

- MVP 先做核心 3 屏，不要一开始做 25 屏；其余屏幕按需扩展。
- 明确哪些是必须屏、哪些是后续屏、哪些只是模式/弹窗而不是新屏。
- 不允许“没有需求来源的屏幕”进入设计。

## 2. 读取输入

至少阅读：

- 需求里的 GUI 需求、用户场景、语言/本地化、报警/故障显示
- 硬件选型里的显示、触摸/按键/编码器、RAM/Flash、显示接口
- 功能拆解里的模块、状态、事件、数据契约
- 已有 UI 设计、截图、品牌规范、字体/图标/License 约束
- 现有代码的 GUI 结构（如果已有工程）

把“屏幕/控件会涉及的数据和事件”追溯回功能拆解；不要设计没有数据来源或没有模块负责的控件。

先建立 `docs/ui/constraint-trace.md`（由 `assets/ui-constraint-trace-template.md` 填写）和输入/焦点矩阵；如果输入能力不足或冲突，先回退硬件选型，不要用 UI 假设补齐。

## 3. 第一阶段：信息架构与导航（先确认，别先画高保真）

按任务形状从 `references/08-screen-patterns.md` 选屏幕模式（单值主屏、列表/选择、设置/表单、状态/告警、多对象并列、多步流程、确认/弹窗、文本输入等）；模式是结构参考，不是产品模板，必须由需求和硬件选型推导。

输出并让用户确认：

- 屏幕清单（ID、名称、目的、主要操作）
- 屏幕流转图：入口、主页、返回、弹窗、超时/报警回退
- 导航层级：建议不超过 2～3 层；物理返回键/手势/编码器如何工作
- 每屏有哪些状态：正常、加载、空数据、错误/离线、禁用、数据过期、报警
- UI 与 app 状态的映射：UI 导航状态 ≠ 业务状态机；UI 不复制业务判断
- 输入焦点顺序（触摸/编码器/按键）
- 屏幕缩略图/线框（可用 `ui-design` 或设计工作台，先不追求最终视觉）

**门**：屏幕清单、导航、关键状态未确认，不进入高保真。

## 4. 第二阶段：视觉系统与设计 token

> 可复用已有 `ui-design` 做视觉探索，用 `aidogui-designer-lvgl` 或 LVGL PC 模拟器做原生预览；它们不是硬依赖。设计交付仍以 `docs/ui/` 的 screen cards/tokens/契约为准，不能只交一张 HTML/截图。

默认先给 **1 个主方向**；用户要求时才给 2～3 个低成本候选。先写方向卡（用 `assets/direction-card-template.md`）：用户/任务、主角/主动作、基线/偏离、方向、字体/色彩/主视觉、动效/状态；还要写 MCU 可行性结论。选定一个后落 token：

- 颜色：背景/表面/主色/文本/边框/危险/警告/成功/禁用；**组件库默认同时支持深色和浅色两套主题**，两套都必须完整；项目明确只做一种时要在约定书写明
- 状态：default/pressed/focused/selected/disabled/error
- 字体：中文子集、字号阶梯、行高、字重；只保留实际需要的字形
- 间距/栅格/圆角/边框/阴影
- 图标：一套图标来源；符号字体/矢量/少量位图的选择
- 动效：时长、缓动、哪些场景使用
- 无障碍：对比度、颜色不单独承载信息、焦点可见

规则：

- 普通文本对比度以 **4.5:1** 为基线；重要状态同时用文字/图标，不只靠颜色。
- 深色/浅色使用同一套语义 token 名；组件不得写死颜色、不得按“深色/浅色”写两套分支；两套主题都要检查对比度和状态。
- 触摸目标要结合物理尺寸/DPI；常见社区示例使用 40～56 px 作为参考，不要把它当所有屏幕的硬性常量。
- 小屏/低资源优先“样式驱动”（圆角、边框、简单形状、纯色/渐变），少用大图片和大量阴影/透明。
- 中文不能使用未裁剪的完整字库；按实际字符集裁剪，字体/字号数量要纳入预算。
- 字体/字符集：使用 `assets/font-subset-plan-template.md` 做实际字形清单/字号/Flash 预算；不要把完整字库当默认。
- 组件选择：用 `assets/component-catalog-v8-v9.md` 判断原生/组合、状态、v8/v9 差异和资源成本。
- 设计 token ↔ 代码主题同步：使用 `assets/design-token-sync-template.md` 在实现前确认语义值和两套主题，避免文档与 `ui_theme.c/h` 漂移；代码侧可用 `scripts/check_ui_theme.py` 检查双主题完整性和硬编码颜色。
- 视觉方向确认前，不生成大量屏幕高保真图。
- 候选之间至少有两处不同（版式/主视觉/信息密度/主操作），不能只换颜色。

## 5. 第三阶段：屏幕规格和组件库

每个屏幕一张 **screen card**，至少包含：

- 屏幕 ID、名称、目标分辨率/方向、输入方式
- 目的、入口/退出、主要操作、返回/取消
- 数据字段、来源、刷新频率、空/错误/过期状态
- 事件/命令、消费者、payload、上下文
- 布局结构（Flex/Grid/绝对坐标的理由）
- 控件树、控件 ID、组件引用
- 状态与交互（touch/encoder/focus/pressed/disabled）
- 资源（图片/字体/图标）、预计 Flash/RAM
- 验收条件

同时建立组件库，先定义可复用组件：

- 状态栏、导航栏/返回、卡片、数值块、开关/按钮、列表/表格、图表/仪表、弹窗、Toast、空/错误状态、加载状态、屏幕键盘
- 每个组件定义 anatomy、状态、token、事件、LVGL 控件映射；组件选择参考 `assets/component-catalog-v8-v9.md`。
- 屏幕优先复用组件，不要每屏复制样式
- 交付**组件使用清单**：组件 ID（对应 `ui_comp_<id>`）、使用屏幕、依赖组件；只列最终实际使用的组件。代码生成据此只复制使用组件及依赖，未使用组件不会生成。

### 5.1 组件使用清单与 `ui-spec.json`

- 人读输出是 `<系统>UI设计文档.md`、screen cards、tokens、事件/数据契约；**机器可读单一事实源**是 `docs/ui/ui-spec.json`（模板 `assets/ui-spec.template.json`）。
- `ui-spec.json` 至少包含：`screens`、`components`、`data_bindings`、`events`、`assets`、`lvgl_version`、`kit_version`。
- 每个 `components` 条目写 `id`（对应 `ui_comp_<id>`）、`used_by`、`dependencies`；必须包含依赖闭包，只列实际使用组件。
- 每个 screen 写稳定 `id`、`name`、`initial`、`components`、`objects`、状态、事件和资产引用；事件 ID 稳定，数据绑定引用功能拆解的 `SIG-*`。
- 代码生成阶段的 `ui_manifest.json` 必须由 `ui-spec.json` 生成/核对，不得手工另写一份互相漂移的清单。
- 生成后运行 `scripts/check_ui_spec.py --project-root .`；校验失败不得交接给代码生成。

## 6. LVGL 交接设计

- 确定 LVGL 版本对应的 API/组件可用性；设计规格保持版本中立，实现映射标版本。
- 屏幕/对象命名要稳定：屏幕 ID、对象 ID、事件 ID 与代码生成契约一致。
- 建议结构（由代码生成阶段落地）：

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

- 采用 GUI Guider 风格：代码生成阶段把生成物放 `ui/generated/`，手写逻辑放 `ui/custom/`；生成区不手改，custom 区不被覆盖。
- 组件只生成实际使用的：`ui/ui_kit/` 只保留使用组件（含依赖）、主题和裁剪后的 `ui_kit.h`；未使用组件不得生成或复制。
- 屏幕生命周期：按需创建/销毁，避免启动时把所有屏幕都创建；25 屏 demo 是压力测试，不是默认要求。
- 数据绑定：app 提供 UI model/快照；UI 只渲染和发事件；数据刷新要限频。
- 并发：LVGL 只在单一 UI 任务/主循环访问；其它任务通过队列/消息；ISR 不操作 LVGL。
- UI 不直接访问传感器、GPIO、DMA、寄存器或 BSP 硬件接口；只调用 app 公开接口/消息。
- 不把业务规则/协议/存储逻辑写进 UI。
- `lv_conf.h` 放 `ui/`；LVGL 源码放 `middleware/lvgl/`，不要放 `ui/`。

`lvgl-version-matrix.md` 要标明 8.x/9.x 的显示、缓冲、样式、控件等差异；不要直接复用另一版本的 API 片段。

## 7. 资源、性能与刷新

设计阶段必须给出可核查预算：

- 显示缓冲：全屏/局部、单缓冲/双缓冲、是否 DMA；计算
  `width × height × bytes_per_pixel × buffer_count`
- 字体/图片/图标/动画：每个资源的大小、数量、来源、License
- LVGL 对象/额外 RAM、应用数据、队列、字体缓存
- 目标 FPS/最大帧时间、数据更新频率、动画数量
- 阴影、透明、渐变、Lottie/重动画的使用上限
- 数据刷新限频：传感器/图表不要用采样频率直接刷新 UI；明确 UI 更新频率

参考原则（LVGL FAQ）：

- 增大显示缓冲通常有助于速度
- 双缓冲 + DMA 可以并行刷新
- 显示缓冲放内部 RAM（如果硬件允许）
- 内存紧张时，按需创建控件并在不再使用时删除

必须在 PC/目标板实测；不能只看桌面截图。800×480 RGB565 单帧约 750 KiB，320×240 约 150 KiB；先算内存再定设计。

## 8. 验证

- 用相同 LVGL 版本、分辨率、色深、输入方式做 PC 模拟器/设备预览。
- 检查：截断/重叠/越界、对比度、触摸目标、焦点、长文本、中文、深/浅色、错误/空/加载。
- 输入测试：触摸、编码器/按键焦点、软键盘、返回/取消、超时。
- 目标板测试：裁剪/内存、刷新、触摸坐标、DMA/显示时序。
- 使用 `ui-review-checklist.md` 逐项签字；不要用“看起来不错”代替验收。
- 代表性屏幕完成后做一次**独立只读评审**（优先另一个能看图的 Agent/评审者）：只看截图、屏幕卡、token/预算，不改文件；按 `references/07-review-and-governance.md` 输出阻塞/重要/建议三级问题，并用 `assets/ui-review-report-template.md` 记录。
- 使用 `assets/ui-screenshot-baseline-template.md` 记录 host/目标板截图基线；可用 `scripts/compare_ui_screenshots.py` 比较当前截图与基线，代码/主题/字体变化后对比，不静默覆盖非预期差异。
- 没有独立评审者时至少写清“未独立评审”的原因；不要把自查冒充独立评审。
- 如果环境有 `aidogui-designer-lvgl` 或 LVGL PC 模拟器，优先用 LVGL 原生预览；HTML 设计稿只能用于早期线框确认，不能代替目标实现验证。
- 设计文档之间冲突时按 `references/07-review-and-governance.md` 的优先级列出并决定，不静默合并。

## 9. 输出与交接

必须产出（项目根目录 + `docs/ui/`）：

```text
<系统>UI设计文档.md                  # 总文档
docs/ui/
├── screens/<screen-id>.md          # 每屏 screen card
├── design-tokens.md                # 颜色/字体/间距/状态/动效
├── ui-event-contract.md             # UI model / 事件 / 命令
├── ui-spec.json                     # 机器可读交接单一事实源（屏幕/组件/依赖/事件/绑定）
├── asset-budget.md                  # 字体/图片/动画/显示缓冲预算
├── hardware-interface-requirements.md # 给硬件搭建的显示/触摸/背光/输入需求
├── constraint-trace.md               # 需求/硬件/性能 → UI 决定追溯
├── input-focus-matrix.md             # 输入能力、焦点、按键/编码器职责
├── font-subset-plan.md                # 字体/字符集/字号/Flash 预算（按字体裁剪需要）
├── design-token-sync.md               # 设计 token ↔ 代码主题核对（与代码主题对接时）
├── baselines/                        # 可选：host/目标板截图基线
├── directions/                      # 可选：方向卡/低成本候选
├── reviews/                         # 独立评审报告与复检记录
├── mockups/                         # 可选：LVGL 原生预览/截图/设计稿
└── ui-review-checklist.md           # 已填写的检查结果
```

总文档至少包含：约束、信息架构、导航、设计系统、屏幕清单、数据/事件契约、资源/性能预算、验收记录、未决项。约束追溯矩阵、输入/焦点矩阵、屏幕模式和方向卡都必须由需求/硬件选型推导，不使用某个产品的默认页面、按键数量或业务状态。

交接：

- 给硬件搭建：显示/触摸/背光 PWM/按键/编码器/接口需求，确认引脚与电气可实现。
- 给代码生成：`ui-spec`、屏幕卡、tokens、事件/数据契约、资源/性能预算、已确认的 LVGL 版本。
- 给用户：设计选择、主要屏幕、已做的截断/性能/输入验证、仍需上板确认的项。

## 10. 自检与反模式

- [ ] 确认了 GUI 缺口、显示/输入/内存和 LVGL 版本
- [ ] 约束追溯矩阵已建立，页面/关键控件能追溯到需求或硬件来源
- [ ] 输入/焦点矩阵已建立，输入设备数量/命名来自硬件选型，未按产品预设
- [ ] 屏幕模式由需求/硬件推导，没有照搬某个产品的页面或默认按键数
- [ ] UI 来源和风格已经用户确认
- [ ] 默认一个主方向；候选方向是低成本方向卡，不是默认多套完整高保真
- [ ] 信息架构/导航先于高保真确认
- [ ] 屏幕有状态、数据、事件、跳转和验收条件
- [ ] 颜色/字体/间距/状态 token 明确，中文/对比度/焦点已检查
- [ ] 字体/字符集清单和 Flash 预算已按实际文案估算
- [ ] 设计 token 与代码主题已核对，未写死颜色/按主题分支
- [ ] 已建立 host/目标板截图基线并能识别非预期差异
- [ ] 资源/显示缓冲/帧时间有预算
- [ ] 使用 Flex/Grid 或给出绝对坐标理由
- [ ] UI 不直接访问硬件；只通过 app 接口/事件
- [ ] 单 UI 任务/主循环；无 ISR 操作 LVGL
- [ ] 已做输入、长文本、错误/空状态、目标分辨率验证
- [ ] 代表性屏幕已做独立只读评审，或写明未评审原因
- [ ] 设计文档冲突已列出并按优先级决定
- [ ] `docs/ui/ui-spec.json` 已生成并通过 `scripts/check_ui_spec.py`；组件/屏幕/事件/数据绑定与 screen cards 一致
- [ ] 组件使用清单包含依赖闭包，且不含未使用组件
- [ ] 代码生成交接包完整，未把设计稿当实现

反模式：

- 只给一张漂亮截图，没有状态/数据/事件/验收。
- 设计桌面分辨率/鼠标交互；忽略目标 DPI、触摸/编码器。
- 把业务逻辑、协议、存储写进 UI。
- UI 直接读传感器/GPIO/DMA/HAL。
- 不做字体裁剪/图片预算；把完整中文字库塞进 Flash。
- 默认 800×480 全屏双缓冲，忽略 RAM。
- 一开始做 25 屏或大量动画；MVP 未验证就扩屏幕。
- 把 LVGL 源码放 `ui/`，或要求用付费工具生成物当唯一设计源。
- 用 HTML 设计稿直接当 LVGL 实现；不验证版本/渲染/资源。
- 设计阶段生成最终 `ui/*.c`，与代码生成阶段重复所有代码。

## 11. 参考文件

- `references/01-inputs-and-constraints.md`
- `references/02-information-architecture.md`
- `references/03-design-system.md`
- `references/04-screen-specs.md`
- `references/05-lvgl-handoff.md`
- `references/06-performance-and-validation.md`
- `references/07-review-and-governance.md`
- `references/08-screen-patterns.md`

### assets

- `assets/ui-spec-template.md`
- `assets/ui-spec.template.json`：`docs/ui/ui-spec.json` 机器可读模板
- `assets/screen-card-template.md`
- `assets/design-tokens-template.md`
- `assets/ui-event-contract-template.md`
- `assets/display-profiles.md`
- `assets/archetypes.md`
- `assets/asset-budget-template.md`
- `assets/lvgl-version-matrix.md`
- `assets/ui-review-checklist.md`
- `assets/direction-card-template.md`
- `assets/ui-review-report-template.md`
- `assets/ui-constraint-trace-template.md`
- `assets/input-focus-matrix-template.md`
- `assets/component-catalog-v8-v9.md`
- `assets/font-subset-plan-template.md`
- `assets/design-token-sync-template.md`
- `assets/ui-screenshot-baseline-template.md`

### scripts

- `scripts/check_ui_theme.py`：检查 `UI_COLOR_*` 双主题完整性、palette 缺项、组件硬编码颜色/主题分支
- `scripts/compare_ui_screenshots.py`：比较基线/当前 PNG，输出缺失、新增、尺寸和像素差异；需要 Pillow 时生成并排 diff 图
- `scripts/README.md`：用法、依赖和退出码
- `scripts/check_ui_spec.py`：校验 `docs/ui/ui-spec.json` 的屏幕/组件/依赖/事件/绑定结构，并核对组件文件与 screen card

`examples/example-thermostat-320x240.md` 只是格式示例，不是默认设计模板；页面、屏幕模式和组件必须由项目需求与硬件选型推导。
- `examples/example-thermostat-320x240.md`
