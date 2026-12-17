/**
 * @file ui_widgets_template.h
 * @brief 共享控件初始化入口模板（生成到 ui/generated/ui_widgets.c/h）.
 */
#ifndef UI_WIDGETS_TEMPLATE_H
#define UI_WIDGETS_TEMPLATE_H

#ifdef __cplusplus
extern "C" {
#endif

/** @brief 构建/初始化跨屏幕共享控件（无共享控件时为空函数）. */
void ui_widgets_init(void);

#ifdef __cplusplus
}
#endif

#endif /* UI_WIDGETS_TEMPLATE_H */
