/**
 * @file ui_custom_template.h
 * @brief UI 手写扩展模板（复制到 ui/custom/ui_custom.c/h，生成器不覆盖）.
 */
#ifndef UI_CUSTOM_TEMPLATE_H
#define UI_CUSTOM_TEMPLATE_H

#ifdef __cplusplus
extern "C" {
#endif

/** @brief 首屏创建后的 UI 层手写补充. */
void ui_custom_init(void);

/** @brief UI 销毁前的手写清理. */
void ui_custom_deinit(void);

#ifdef __cplusplus
}
#endif

#endif /* UI_CUSTOM_TEMPLATE_H */
