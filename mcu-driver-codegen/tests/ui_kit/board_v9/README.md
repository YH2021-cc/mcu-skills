# v9 板级交互测试页

`ui_ep_test.c/.h` 是 v9（LVGL 9.6.0 + v9 UI kit）的实板测试页，已在正点原子
精英版 STM32F103ZE、320×480、NT35310、XPT2046 上通过 ST-Link 烧录并验证。

## 文件

- `ui_ep_test.h`：入口 `ui_ep_test_init()`。
- `ui_ep_test.c`：顶部翻页栏 + 8 个可滚动测试页。

## 接入

放到工程的 `User/`，在 `ui_theme_init()` 之后调用：

```c
#include "ui_ep_test.h"

ui_ep_test_init();
```

该页需要工程已提供 `lv_port_disp` / `lv_port_indev`（v9 的 `lv_display_t`、
`lv_indev_t` API）和正常的 1 ms LVGL tick。

## 板上参数

v9 的绘制和对象占用比 v8 大，本测试在 STM32F103 的 64KB SRAM 上使用以下配置：

- `LV_MEM_SIZE`：40 KB
- `Stack_Size`：8 KB（修改 startup 文件；4 KB 会白屏/进入 HardFault）
- `LV_DRAW_LAYER_SIMPLE_BUF_SIZE`：8 KB
- 显示缓冲：320×2 像素（RGB565）以给 LVGL heap 留空间
- v9 UI kit 和 LVGL 9.6.0 源码

## 页面

| 页 | 内容 |
| --- | --- |
| 1 | Text、Typography、Link、Icon、Divider、Space、Container、Layout、Scrollbar、Splitter |
| 2 | Form、FormItem、Radio、Rate、InputOTP、InputTag、屏幕键盘 |
| 3 | Autocomplete、Mention、Cascader、Transfer |
| 4 | ColorPickerPanel、ColorPicker、DatePickerPanel、DatePicker |
| 5 | TimePicker、TimeSelect、DateTimePicker、Calendar |
| 6 | Avatar、Tag、Result、Skeleton、Descriptions、Timeline、Tree、TreeSelect、Tabs、Collapse |
| 7 | Carousel、InfiniteScroll、Tour、Affix、Steps、Backtop、Anchor、Breadcrumb、Pagination、Watermark |
| 8 | Popover、Popconfirm、Notification、Drawer、Menu、DropdownMenu |

页面 2 有 `KB OTP` / `KB TAG` 按钮，屏幕键盘初始绑定 InputOTP，切换后绑定 InputTag。
InputOTP 测试页初始为空，避免 `p_value` 预先填满 `max_length` 后无法继续输入。

## v9 移植中修复的问题

- **白屏 / HardFault**：初始 4 KB 栈在 v9 刷新时溢出，显示只完成首帧 flush。
  改为 8 KB 栈后恢复；该故障可通过 CFSR=0x400（IMPRECISERR）和接近栈底的 SP 观察到。
- **打开下拉框卡死**：Form 页原来同时放 4 个带下拉/列表的控件，内存只剩约 5.3 KB；
  打开下拉列表时 LVGL heap 不足。将 Form 拆成 Form A/Form B，Date/Time 拆成
  Date A/Date B，最终为 8 页；拆分后各页至少剩余约 12 KB heap。
- **Rate 显示矩形**：默认 Montserrat 字体没有 ★/☆ 字形；rate 改为可移植的
  `*` / `-` 兜底。
- **InputOTP 无法继续输入**：测试页原来把 6 位值填满 `max_length=6`；改为空初值，
  并加屏幕键盘测试。
- **DateTimePicker 看起来像日历**：组件实际是“日历 + 时间滚轮”纵向组合；
  在 320×480 上时间滚轮位于日历下方，需要继续向下滚动后可见。

## 验证记录

- Keil ARMCC：0 errors（LVGL 9.6 源码有 1993 条既有编译警告）。
- ST-Link 烧录与校验成功。
- 8 页逐页翻页交互正常；Rate/InputOTP/InputTag、下拉框、DateTimePicker、浮层和
  回调计数均在板上确认。
