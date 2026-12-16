# v8 组件库组装测试

测试环境：LVGL 8.3.11 host 构建，320×240，RGB565，单全屏缓冲 + 软件 flush；没有接真实屏幕或开发板。字体使用 host 的 Montserrat（中文项目请换成裁剪纸库）。

## 测试 1：基础组件组装

- 状态栏 + 卡片 + 读数 + 启动/主题/弹窗按钮 + 弹窗
- 验证按钮回调、弹窗打开、弹窗确认回调
- 验证运行期深/浅主题切换

截图：

- `v8-assembly-dark.png`
- `v8-assembly-light.png`
- `v8-dialog-dark.png`

## 测试 2：控件组件组装

- 开关、滑块、进度条、复选、圆弧
- 验证初值、回调、setter
- 验证运行期深/浅主题切换和复选框 checked 对勾

截图：

- `v8-controls-dark.png`
- `v8-controls-light.png`

## 结论

- LVGL 8.3.11 下组装测试通过；组件由 `lv_btn` / `lv_obj` / `lv_label` / `lv_switch` / `lv_slider` / `lv_bar` / `lv_checkbox` / `lv_arc` 等内置控件实现。
- 两个测试均在 host 上通过；未做目标板运行。
- v9 组件用 LVGL 9.6.0 头文件完成 `-Werror` 编译检查；尚未做 v9 host 运行或目标板运行。
