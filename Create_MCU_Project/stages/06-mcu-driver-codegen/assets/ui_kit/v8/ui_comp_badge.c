/**
 * @file    ui_comp_badge.c
 * @brief   LVGL v8 状态徽标组件
 */
#include "ui_comp_badge.h"
#include "ui_theme.h"

static ui_style_id_t ui_comp_badge_style(ui_comp_badge_severity_t severity)
{
    if (severity == UI_COMP_BADGE_INFO) {
        return UI_STYLE_BADGE_INFO;
    }
    if (severity == UI_COMP_BADGE_WARNING) {
        return UI_STYLE_BADGE_WARNING;
    }
    if (severity == UI_COMP_BADGE_DANGER) {
        return UI_STYLE_BADGE_DANGER;
    }
    return UI_STYLE_BADGE_NEUTRAL;
}

static ui_style_id_t ui_comp_badge_label_style(ui_comp_badge_severity_t severity)
{
    if (severity == UI_COMP_BADGE_INFO) {
        return UI_STYLE_LABEL_SMALL_ACCENT;
    }
    if (severity == UI_COMP_BADGE_WARNING) {
        return UI_STYLE_LABEL_SMALL_WARNING;
    }
    if (severity == UI_COMP_BADGE_DANGER) {
        return UI_STYLE_LABEL_SMALL_DANGER;
    }
    return UI_STYLE_LABEL_SMALL_MUTED;
}

err_t ui_comp_badge_init(ui_comp_badge_t *p_badge, lv_obj_t *p_parent,
                         const ui_comp_badge_cfg_t *p_cfg)
{
    if (p_badge == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }

    p_badge->p_root = lv_obj_create(p_parent);
    if (p_badge->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_badge->p_root);
    lv_obj_add_style(p_badge->p_root, ui_theme_style(ui_comp_badge_style(p_cfg->severity)),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_badge->p_root, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_badge->p_root, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(p_badge->p_root, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);
    lv_obj_clear_flag(p_badge->p_root, LV_OBJ_FLAG_SCROLLABLE);

    p_badge->p_label = lv_label_create(p_badge->p_root);
    if (p_badge->p_label == NULL) {
        lv_obj_del(p_badge->p_root);
        p_badge->p_root = NULL;
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_badge->p_label);
    lv_obj_add_style(p_badge->p_label, ui_theme_style(ui_comp_badge_label_style(p_cfg->severity)),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_badge->p_label, (p_cfg->p_text == NULL) ? "" : p_cfg->p_text);
    p_badge->severity = p_cfg->severity;
    return ERR_OK;
}

void ui_comp_badge_destroy(ui_comp_badge_t *p_badge)
{
    if (p_badge == NULL) {
        return;
    }
    if (p_badge->p_root != NULL) {
        lv_obj_del(p_badge->p_root);
        p_badge->p_root = NULL;
    }
    p_badge->p_label = NULL;
}

void ui_comp_badge_set_text(ui_comp_badge_t *p_badge, const char *p_text)
{
    if (p_badge == NULL || p_badge->p_label == NULL) {
        return;
    }
    lv_label_set_text(p_badge->p_label, (p_text == NULL) ? "" : p_text);
}

void ui_comp_badge_set_severity(ui_comp_badge_t *p_badge,
                                ui_comp_badge_severity_t severity)
{
    lv_obj_t *p_label;

    if (p_badge == NULL || p_badge->p_root == NULL || p_badge->p_label == NULL) {
        return;
    }
    if (severity != UI_COMP_BADGE_NEUTRAL && severity != UI_COMP_BADGE_INFO &&
        severity != UI_COMP_BADGE_WARNING && severity != UI_COMP_BADGE_DANGER) {
        return;
    }
    if (p_badge->severity == severity) {
        return;
    }
    lv_obj_remove_style(p_badge->p_root, ui_theme_style(ui_comp_badge_style(p_badge->severity)),
                        LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(p_badge->p_root, ui_theme_style(ui_comp_badge_style(severity)),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    p_label = p_badge->p_label;
    lv_obj_remove_style(p_label, ui_theme_style(ui_comp_badge_label_style(p_badge->severity)),
                        LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(p_label, ui_theme_style(ui_comp_badge_label_style(severity)),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    p_badge->severity = severity;
}
