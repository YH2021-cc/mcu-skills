/**
 * @file    ui_comp_badge.h
 * @brief   LVGL v9 状态徽标组件
 */
#ifndef UI_COMP_BADGE_H
#define UI_COMP_BADGE_H

#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    UI_COMP_BADGE_NEUTRAL = 0,
    UI_COMP_BADGE_INFO,
    UI_COMP_BADGE_WARNING,
    UI_COMP_BADGE_DANGER
} ui_comp_badge_severity_t;

typedef struct {
    lv_obj_t *p_root;
    lv_obj_t *p_label;
    ui_comp_badge_severity_t severity;
} ui_comp_badge_t;

typedef struct {
    const char *p_text;
    ui_comp_badge_severity_t severity;
} ui_comp_badge_cfg_t;

err_t ui_comp_badge_init(ui_comp_badge_t *p_badge, lv_obj_t *p_parent,
                         const ui_comp_badge_cfg_t *p_cfg);
void ui_comp_badge_destroy(ui_comp_badge_t *p_badge);
void ui_comp_badge_set_text(ui_comp_badge_t *p_badge, const char *p_text);
void ui_comp_badge_set_severity(ui_comp_badge_t *p_badge,
                                ui_comp_badge_severity_t severity);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_BADGE_H */
