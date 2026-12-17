# GUI / LVGL 规则

> 只有需求文档需要 GUI 时启用；是否使用 LVGL、LVGL 版本、UI 来源必须在 prework 中确认。
> GUI 项目应先读取 `<系统>UI设计文档.md`/`docs/ui/` 的屏幕卡、token、事件/资源/性能契约。
> 代码生成阶段负责生成 `ui/`；设计阶段只交付规格。

## 0. UI 设计输入与边界

- 读 UI 设计文档中的屏幕卡、设计 token、UI 数据/事件契约、资源/性能预算、LVGL 版本。
- 代码生成阶段写 `ui/generated/`、`ui/custom/`、`ui/lv_conf.h` 和资源转换。
- UI 只调用 app 对外接口/消息；不读取传感器、GPIO、DMA、寄存器，不调用 BSP 硬件接口。
- UI 不写业务规则、协议、存储逻辑。
- 用户选择 LVGL 8.x 后只使用 `assets/ui_kit/v8/`；选择 9.x 后只使用 `assets/ui_kit/v9/`。两套独立，不互相 include、不用同一份 `#if` 双版本。
- 组件只生成实际使用的：从 UI 设计、屏幕卡和生成代码中收集 `ui_comp_*` 引用，并补齐组件依赖闭包；**未使用组件不得生成，也不得复制到 `ui/ui_kit/`**。
- LVGL 源码统一放 `middleware/lvgl/`，不修改上游，不放进 `ui/`；核心平台库（FreeRTOS、LwIP、FatFs、LVGL）都放 `middleware/<name>/`，`third_party/` 放其他独立库。

## 1. 目录：GUI Guider 风格 generated/ + custom/

```text
ui/
├── generated/                    # 生成区：可重复生成，不手改
│   ├── ui_init.c/h               # UI 入口：主题 + 首屏 + custom hooks
│   ├── ui_manifest.json          # 组件/屏幕/对象/事件/资源 ID 清单
│   ├── ui_events.c/h             # 集中事件绑定与分发
│   ├── ui_widgets.c/h            # 共享控件/对象构建（如有）
│   ├── ui_screens/
│   │   ├── ui_screen_<id>.c/h    # 一屏一文件
│   │   └── ...
│   └── ui_assets/                # 字体、图片、静态 UI 数据（生成或转换）
├── custom/                       # 手写区：生成器不覆盖
│   ├── ui_custom.c/h             # 稳定 custom hooks
│   ├── ui_screen_<id>_custom.c/h # 可选：单屏手写逻辑
│   └── ...
├── ui_kit/                       # 仅主题 + 实际使用组件 + 裁剪后的 ui_kit.h
└── lv_conf.h                     # 只维护一份 UI 配置
```

- `generated/` 由代码生成器生成；重新生成会覆盖，不允许手改，否则改动会丢失。
- `custom/` 是用户代码区；生成器只创建缺失的空模板，不覆盖已有文件。
- `ui_kit/` 是“使用子集”工作副本：只包含 `ui_theme.*`、实际使用的 `ui_comp_*.c/h` 及其依赖，以及按使用集合裁剪的 `ui_kit.h`。**不得把 `assets/ui_kit/v8/` 或 `v9/` 整目录复制过来**。
- 生成器按 `ui_manifest.json` 的 `components` 同步 `ui/ui_kit/`：补齐使用组件及依赖，删除不再使用的 `ui_comp_*`；`ui_kit.h` 只 include 主题和最终组件集合。
- `ui_kit/` 里的组件文件来自上游/组件库，不手改；需要定制时放 `ui/custom/`，不要改 `ui/ui_kit/`。
- `lv_conf.h` 放 `ui/`，通过 include path 提供，不在别处复制第二份；生成器不得每次重建配置文件。
- 重新生成覆盖 `ui/generated/`，并按使用清单同步 `ui_kit/` 组件子集；`ui/custom/` 与 `ui/lv_conf.h` 的既有用户内容必须保留。
- `ui/generated/ui_assets/` 之外若需单独维护手写资源，放 `ui/custom/assets/` 并在 manifest 登记。
- 屏幕 ID、对象 ID、事件 ID、资源 ID 在 UI 设计阶段确定，必须稳定；重新生成不能改变名字。

## 2. 生成文件契约

### ui_init

`ui/generated/ui_init.c/h` 是 UI 入口：

```c
err_t ui_init(void);
void ui_deinit(void);
```

- `ui_init()` 只做 UI 层初始化：主题、`ui_widgets_init`、首屏、`ui_events_init`、UI 焦点/输入组、custom init。
- `ui_init()` 不负责 `lv_init()`、LCD/触摸驱动、flush、tick；这些由 BSP/LVGL port 和 app/main 完成。
- `ui_init()` 在 `lv_init()`、显示/输入设备注册之后调用。
- 建议启动顺序固定为：`bsp_board_init()`（含 `lv_init` + 显示/输入 port + tick）→ `ui_init()` → `app_init()` → 主循环/RTOS；GUI 工程定义 `APP_USE_GUI=1`。`app_main_bare.c`/`app_main_rtos.c` 已用该宏放置 `ui_init()` 调用。
- 首屏由 manifest 的 `initial` 屏幕决定。
- 实际生成时可以替换 `ui_screen_template` 为初始屏幕的 `ui_screen_<id>_create()`。

### 屏幕

每屏一个文件，放在 `ui/generated/ui_screens/`：

```c
err_t ui_screen_<id>_create(void);
void ui_screen_<id>_destroy(void);
void ui_screen_<id>_update(const ui_screen_<id>_model_t *p_model);
```

- `create` 只创建本屏控件；不带业务判断，不访问硬件。
- `destroy` 释放本屏控件；页面离开时调用。
- `update` 只按 app 提供的模型刷新显示。
- 屏幕对象句柄放 `.c` 内部静态变量，不通过头文件暴露 `lv_obj_t`。
- 按需创建/销毁，不在启动时创建所有屏幕。
- 可选：生成器为每屏创建 `ui/custom/ui_screen_<id>_custom.c/h`，由该屏在初始化末尾调用。

### 事件

- 生成文件：`ui/generated/ui_events.c/h`。
- 生成回调命名：`ui_event_<screen>_<widget>_<event>()`。
- 回调只调用 app 公开接口/消息，或转给 `ui_custom_*` hook。
- 不在回调里写控制算法、协议解析、存储业务。
- 回调必须带 `void *p_ctx`；回调上下文（UI 任务/主循环）写注释。

### 清单

`ui/generated/ui_manifest.json` 是生成器生成的产物，必须从 `docs/ui/ui-spec.json` 派生/核对（不手工另写）；`ui-spec.json` 是设计侧单一事实源。生成器还要检查两者 screen/component/event ID 一致。至少包含：

```json
{
  "schema_version": 1,
  "lvgl_version": "9.6.0",
  "kit_version": "v9",
  "components": [
    {
      "id": "<component_id>",
      "file": "ui_comp_<component_id>",
      "used_by": ["<screen_id>"],
      "dependencies": ["<component_id>"]
    }
  ],
  "screens": [
    {
      "id": "<screen_id>",
      "file": "ui_screen_<screen_id>",
      "initial": true,
      "objects": ["<object_id>"],
      "events": ["<event_id>"]
    }
  ],
  "assets": []
}
```

- `kit_version` 记录所选组件库版本（v8/v9），不能与 `lvgl_version` 混用。
- `components` 是唯一的使用清单：直接使用 + 依赖闭包；`file` 固定为 `ui_comp_<component_id>`。每条 `dependencies` 记录直接依赖，闭包中的组件也必须各自出现在 `components` 中。
- 重新生成时以清单为输入；清单变化必须反映到稳定符号。
- `ui/ui_kit/` 的 `ui_comp_*.c/h` 文件集合必须与 `components` 一致（另加 `ui_theme.*` 与裁剪后的 `ui_kit.h`）。
- 对象/事件/资源的实际字段可按设计文档扩展，但 ID 不随意改名。

## 3. 自定义代码

- `ui/custom/ui_custom.c/h` 提供稳定 hook，至少：

```c
void ui_custom_init(void);
void ui_custom_deinit(void);
```

- 生成器不得覆盖已有 `custom/` 文件；文件缺失时才补空模板。
- 用户业务逻辑放 `app/`；UI custom 只做 UI 层手写补充（视觉、特殊交互、调试-only），仍不得直接访问硬件。
- 若手写逻辑需要从生成回调进入，生成器应保留稳定的 custom hook；不要把用户代码写进 `ui/generated/`。

## 4. LVGL 源码与构建

- `middleware/lvgl/`：LVGL 上游源码，保留版本、来源、License，不修改；**按当前固件实际链接对象和 include 依赖裁剪，删除 examples/demos/tests/docs/未用平台/未用绘图后端/未用源文件，只保留使用到的文件 + 许可证/README/版本标识**。裁剪后生成/更新 `docs/library-prune.json`，运行 `scripts/check_libraries.py --project-root .`。
- `ui/lv_conf.h`：唯一配置；`LV_CONF_INCLUDE_SIMPLE` 或对应 include 路径按工程配置。
- `ui/ui_kit/`：所选 v8/v9 的**使用子集**；只复制 `ui_theme.*`、实际使用（含依赖）的 `ui_comp_*.c/h`，再生成裁剪后的 `ui_kit.h`。不得整库复制。
- `middleware/lvgl/` 适配/port 代码放 `bsp/`、`middleware/` 或独立 port 文件；不要把 port 代码写进上游源码。

### 4.1 组件子集（强制）

1. 以 `docs/ui/ui-spec.json.components` 为唯一直接使用清单；其中必须来自 UI 设计/屏幕卡并已包含依赖闭包。
2. 递归扫描这些组件头文件中的 `#include "ui_comp_<dep>.h"`，复核依赖闭包；最终集合同步写入 `ui_manifest.json.components`。
3. 只从所选版本的 `assets/ui_kit/v8|v9` 复制：`ui_theme.c/h` + 最终集合中的 `ui_comp_<id>.c/h`。
4. 重新生成 `ui/ui_kit/ui_kit.h`，只 include `ui_theme.h` 和最终集合中的组件头；**不得 include 未使用组件**。
5. 删除 `ui/ui_kit/` 中不在最终集合里的 `ui_comp_*`；不能留下“以前选过但已不再使用”的组件。
6. 生成代码只包含实际使用的组件头（或裁剪后的 `ui_kit.h`）；不要依赖未复制组件也能编译。
7. CMake/Keil 只加入最终子集文件；组件子集变小时，构建清单同步删除旧文件。

**判定标准**：`ui/ui_kit/` 中不存在未在 `ui_manifest.json.components` 里出现的 `ui_comp_*`；`ui_kit.h` 的 include 集合不超出该清单；清单中的每个组件文件都存在。

- 构建必须包含：
  - `ui/generated/*.c`
  - `ui/generated/ui_screens/*.c`
  - `ui/custom/*.c`
  - `ui/ui_kit/*.c`
  - `middleware/lvgl/src/**/*.c`
- include path 必须覆盖：
  - `ui`
  - `ui/generated`
  - `ui/generated/ui_screens`
  - `ui/custom`
  - `ui/ui_kit`
  - `middleware/lvgl`
  - `middleware/lvgl/src`（以及对应版本的公开 include 目录）
- CMake 模板自动收集 UI 生成/手写/kit 和 LVGL 源码；Keil 必须按其分组添加。
- UI 代码不直接 `#include` HAL/寄存器/BSP 头文件。

## 5. 版本与来源

- 代码生成前必须让用户选择 LVGL **8.x 或 9.x**；设计文档已锁定则沿用，不重复问。
- 记录 LVGL 版本、来源/包名、License、存放目录 `middleware/lvgl/`。
- 空项目：从官方/本机获取；失败时让用户提供。
- CubeMX/已有工程：由用户提供或确认来源，不覆盖 CubeMX 自有文件。
- 屏幕/组件生成的 UI 来源可以是用户设计、截图/交互说明或 AI 根据需求设计；必须先确认屏幕清单和关键状态。

## 6. 线程与刷新

- LVGL 对象只在单一 UI 任务/主循环中创建、修改、销毁；其他任务通过队列/消息投递。
- Tick 来源明确（RTOS tick 或 BSP 时间源）；不要在 ISR 中操作 LVGL。
- flush 回调可用 DMA/SPI 异步刷新；DMA 完成时调用对应版本的 flush ready（8.x 常见 `lv_disp_flush_ready()`，9.x 为 `lv_display_flush_ready(disp)`），不要在 flush 回调里死等。
- 刷新/触摸失败要返回错误或重试，不无限等待。
- 大字体/图片放外部 Flash 时检查 buffer 生命周期、权限和对齐。

## 7. 自检

- [ ] 需求需要 GUI，且 LVGL 版本/UI 来源确认
- [ ] LVGL 源码在 `middleware/lvgl/`；`ui/` 中没有 LVGL 源码
- [ ] `ui/generated/` 与 `ui/custom/` 分离；用户代码只在 custom/app
- [ ] `ui_init` 只做 UI 层初始化；显示/触摸驱动由 BSP/port 层初始化
- [ ] 每屏一个生成文件，屏幕按需创建/销毁
- [ ] `ui_manifest.json` 的屏幕/对象/事件 ID 与代码一致
- [ ] 生成回调只调用 app 接口或 custom hook，不写业务/硬件
- [ ] 深/浅主题运行期切换，组件无写死颜色/主题分支
- [ ] `ui/ui_kit/` 只包含使用组件 + 依赖 + 主题；无未使用 `ui_comp_*`；`ui_kit.h` 已裁剪
- [ ] `ui_manifest.json.components` 与 `ui/ui_kit/` 组件文件集合一致
- [ ] CMake/Keil 已加入 generated/custom/ui_kit/LVGL 源和 include
- [ ] `lv_conf.h` 只有一份，版本/来源/License 可查
- [ ] 单一 UI 任务/主循环；无跨任务直接操作 LVGL
- [ ] 资源、字体、图片、License 记录完整
