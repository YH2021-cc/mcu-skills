# UI Kit host smoke tests

针对 `assets/ui_kit/v8` 与 `assets/ui_kit/v9` 的持久化 host 测试。

## 覆盖

`host_v8.c` / `host_v9.c` 各创建一个 320×240 host 显示，初始化全部 83 个组件（原有 30 个 + Element Plus 映射组件 53 个）并测试基础 setter/getter：

- 基础：button、card、status_bar、metric、dialog、navbar
- 控件：switch、slider、progress、checkbox、arc、spinner、led、roller、spinbox
- 文本/选择：textarea、dropdown、list、table、chart、keyboard
- 状态/反馈：toast、loading、empty、error、badge、banner、tooltip
- 表单：segmented、stepper
- Element Plus 映射组件：基础/表单/数据/导航/反馈/其他；由 `host_ep_extra.inc` 统一初始化并销毁
- Element Plus 事件/回调：v8、v9 各 25 项，由 `host_ep_events.inc` 通过 LVGL 事件发送验证
- 运行期深/浅主题切换

这是 host smoke + 事件/回调测试：验证所有组件能编译、初始化、基本操作、主题切换和关键回调；不替代目标板验证或完整交互测试。

## 运行

先准备与项目主版本一致的 LVGL 源码和 host `lv_conf.h`：

- v8：LVGL 8.3.11
- v9：LVGL 9.6.0（v9 UI kit 使用 9.6 API，9.2 不兼容）

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\run_host_test.ps1 `
  -Version v8 `
  -LvglRoot F:\lvgl `
  -ConfDir F:\lvgl\conf
```

`-ConfDir` 省略时使用 `LvglRoot`。v9 用 `-Version v9`，include 路径按 v9 仓库布局处理。

脚本会：

- 收集 LVGL `src`、对应版本 `ui_kit` 的全部 `.c` 和 `host_v8.c`/`host_v9.c`
- 用 `gcc -std=c99 -O0` 语义编译并运行；需要更严格检查时自行加 `-Wall -Wextra`
- 运行生成的可执行文件
- 构建产物放在 `build/`，不进仓库

也可手工按脚本里的 `gcc` 参数编译；测试源本身不依赖具体工程。

## 板级测试

v8 的交互测试页位于 `board_v8/`（6 页，覆盖 53 个 Element Plus 映射组件和 form_item 辅助组件）；v9 的交互测试页位于 `board_v9/`（LVGL 9.6，8 页，含屏幕键盘）。接入方式、内存/栈配置和 320×480 / NT35310 / XPT2046 板级验证记录见各目录 README。板级源码不参与 host 脚本构建。
## 说明

- host 字体使用 Montserrat；生产字体由项目裁剪。
- 不生成屏幕截图；视觉状态见 `design/lvgl-mcu-kit/test/`。
- 全部视觉/输入/资源结论仍需目标板验证。
- 不把测试源/二进制放进固件目标。
