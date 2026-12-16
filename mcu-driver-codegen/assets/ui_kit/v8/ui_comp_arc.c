/**
 * @file    ui_comp_arc.c
 * @brief   LVGL v8 圆弧读数组件（lv_arc）
 */
#include "ui_comp_arc.h"
#include "ui_theme.h"

err_t ui_comp_arc_init(ui_comp_arc_t *p_arc, lv_obj_t *p_parent,
                       const ui_comp_arc_cfg_t *p_cfg)
{
    int32_t width;
    int32_t height;

    if (p_arc == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    if (p_cfg->min >= p_cfg->max) {
        return ERR_INVALID_PARAM;
    }

    p_arc->p_root = lv_arc_create(p_parent);
    if (p_arc->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_arc->p_root);
    lv_obj_add_style(p_arc->p_root, ui_theme_style(UI_STYLE_ARC_MAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(p_arc->p_root, ui_theme_style(UI_STYLE_ARC_INDICATOR),
                     LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_add_style(p_arc->p_root, ui_theme_style(UI_STYLE_ARC_KNOB),
                     LV_PART_KNOB | LV_STATE_DEFAULT);

    width = (p_cfg->width == 0) ? 120 : p_cfg->width;
    height = (p_cfg->height == 0) ? 120 : p_cfg->height;
    lv_obj_set_size(p_arc->p_root, width, height);
    lv_obj_clear_flag(p_arc->p_root, LV_OBJ_FLAG_SCROLLABLE);
    lv_arc_set_range(p_arc->p_root, (int16_t)p_cfg->min, (int16_t)p_cfg->max);
    lv_arc_set_value(p_arc->p_root, (int16_t)p_cfg->value);
    lv_arc_set_rotation(p_arc->p_root, 135);
    lv_arc_set_bg_angles(p_arc->p_root, 0, 270);

    p_arc->p_value = NULL;
    if (p_cfg->p_value_text != NULL) {
        p_arc->p_value = lv_label_create(p_arc->p_root);
        if (p_arc->p_value == NULL) {
            lv_obj_del(p_arc->p_root);
            p_arc->p_root = NULL;
            return ERR_NO_MEM;
        }
        lv_obj_remove_style_all(p_arc->p_value);
        lv_obj_add_style(p_arc->p_value, ui_theme_style(UI_STYLE_LABEL_LARGE),
                         LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_label_set_text(p_arc->p_value, p_cfg->p_value_text);
        lv_obj_center(p_arc->p_value);
    }
    return ERR_OK;
}

void ui_comp_arc_destroy(ui_comp_arc_t *p_arc)
{
    if (p_arc == NULL) {
        return;
    }
    if (p_arc->p_root != NULL) {
        lv_obj_del(p_arc->p_root);
        p_arc->p_root = NULL;
    }
    p_arc->p_value = NULL;
}

void ui_comp_arc_set_value(ui_comp_arc_t *p_arc, int32_t value)
{
    if (p_arc == NULL || p_arc->p_root == NULL) {
        return;
    }
    lv_arc_set_value(p_arc->p_root, (int16_t)value);
}

void ui_comp_arc_set_text(ui_comp_arc_t *p_arc, const char *p_text)
{
    if (p_arc == NULL || p_arc->p_value == NULL) {
        return;
    }
    lv_label_set_text(p_arc->p_value, (p_text == NULL) ? "" : p_text);
}
