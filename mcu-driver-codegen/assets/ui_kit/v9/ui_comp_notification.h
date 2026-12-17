/**
 * @file    ui_comp_notification.h
 * @brief   LVGL v8 通知卡片
 */
#ifndef UI_COMP_NOTIFICATION_H
#define UI_COMP_NOTIFICATION_H

#include <stdbool.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_notification_s ui_comp_notification_t;

typedef struct {
    const char *p_title;
    const char *p_text;
    int32_t width;      /* 0 -> 240 */
} ui_comp_notification_cfg_t;

struct ui_comp_notification_s {
    lv_obj_t *p_root;
    lv_obj_t *p_title;
    lv_obj_t *p_text;
    bool visible;
};

err_t ui_comp_notification_init(ui_comp_notification_t *p_notification,
                                lv_obj_t *p_parent,
                                const ui_comp_notification_cfg_t *p_cfg);
void ui_comp_notification_destroy(ui_comp_notification_t *p_notification);
void ui_comp_notification_show(ui_comp_notification_t *p_notification);
void ui_comp_notification_hide(ui_comp_notification_t *p_notification);
void ui_comp_notification_set_text(ui_comp_notification_t *p_notification,
                                    const char *p_title, const char *p_text);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_NOTIFICATION_H */
