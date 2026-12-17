/**
 * @file ui_events_template.h
 * @brief 生成事件绑定/分发入口模板（生成到 ui/generated/ui_events.c/h）.
 */
#ifndef UI_EVENTS_TEMPLATE_H
#define UI_EVENTS_TEMPLATE_H

#ifdef __cplusplus
extern "C" {
#endif

/** @brief 注册 UI 级事件/分发（在主题初始化后、首屏创建前调用）. */
void ui_events_init(void);

#ifdef __cplusplus
}
#endif

#endif /* UI_EVENTS_TEMPLATE_H */
