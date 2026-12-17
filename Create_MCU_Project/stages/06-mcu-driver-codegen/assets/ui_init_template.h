/**
 * @file ui_init_template.h
 * @brief UI 入口模板（生成到 ui/generated/ui_init.c/h）.
 *
 * ui_init 只初始化 UI 层：主题、共享控件/事件入口、首屏、custom hooks。
 * lv_init、显示/输入驱动、flush、tick 由 BSP/LVGL port 与 app/main 负责。
 */
#ifndef UI_INIT_TEMPLATE_H
#define UI_INIT_TEMPLATE_H

#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

/** @brief 初始化主题、首屏和 custom hooks; 在 lv_init 和显示/输入注册之后调用. */
err_t ui_init(void);

/** @brief 销毁当前屏幕和 UI 层资源. */
void ui_deinit(void);

#ifdef __cplusplus
}
#endif

#endif /* UI_INIT_TEMPLATE_H */
