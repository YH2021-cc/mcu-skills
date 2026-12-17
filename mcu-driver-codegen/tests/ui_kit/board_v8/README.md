# v8 板级交互测试页

`ui_ep_test.c/.h` 是一个针对 LVGL 8 UI kit 的板级测试页，已在正点原子精英版
STM32F103ZE、320×480、NT35310、XPT2046、Keil ARMCC 上编译并烧录验证。

## 文件

- `ui_ep_test.h`：初始化入口 `ui_ep_test_init()`。
- `ui_ep_test.c`：顶层翻页栏 + 6 个可滚动测试页。

## 接入

放到工程的 `User/`，加入 Keil `UI` 分组；在 `ui_theme_init()` 之后调用：

```c
#include "ui_ep_test.h"

ui_ep_test_init();
```

主循环需要正常执行 `lv_timer_handler()`、周期调用触摸读取，并保证
`lv_tick_inc()` 有 1 ms 节拍。

## 页面

| 页 | 内容 |
| --- | --- |
| 1 | Text、Typography、Link、Icon、Divider、Space、Container、Layout、Scrollbar、Splitter |
| 2 | Form、FormItem、Radio、Rate、InputOTP、InputTag、Autocomplete、Mention、Cascader、Transfer |
| 3 | ColorPickerPanel、ColorPicker、DatePickerPanel、DatePicker、TimePicker、TimeSelect、DateTimePicker、Calendar |
| 4 | Avatar、Tag、Result、Skeleton、Descriptions、Timeline、Tree、TreeSelect、Tabs、Collapse |
| 5 | Carousel、InfiniteScroll、Tour、Affix、Steps、Backtop、Anchor、Breadcrumb、Pagination、Watermark |
| 6 | Popover、Popconfirm、Notification、Drawer、Menu、DropdownMenu |

顶部 `PREV` / `NEXT` 放在 `lv_layer_top()`，不会被页面内的 Modal 覆盖。
Popover、Popconfirm、Notification、Drawer、Tour 初始隐藏，测试页提供 `SHOW`
按钮；页面 5 的 Affix/InfiniteScroll 额外放了可见标签用于观察滚动联动。

页面 1 的标签先统一列出组件名，再按顺序创建组件；其余页面按组件逐个标注。
页面 1 的中文注释和英文名称仅用于测试，不是业务 UI 规范。

## 限制

- 该页只用于验证组件能用、能触摸、回调能触发；不是 Element Plus 全量交互复刻。
- 实板测试使用 32 KB LVGL heap，页面切换时销毁上一页内容，避免同时保留全部组件。
- 页面 6 的 Popover、Popconfirm、Notification、Drawer 是隐藏层；点击 `SHOW` 后覆盖
  当前测试页，仍可用顶部 `PREV` / `NEXT` 切走。
