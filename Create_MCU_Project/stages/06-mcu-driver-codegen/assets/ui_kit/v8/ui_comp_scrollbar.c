/**
 * @file    ui_comp_scrollbar.c
 * @brief   LVGL v8 自定义滚动指示器
 */
#include "ui_comp_scrollbar.h"
#include "ui_theme.h"

static void ui_comp_scrollbar_update_thumb(ui_comp_scrollbar_t *p_scrollbar)
{
    int32_t range;
    int32_t span;
    int32_t thumb_size;
    int32_t pos;

    if (p_scrollbar == NULL || p_scrollbar->p_root == NULL ||
        p_scrollbar->p_thumb == NULL) {
        return;
    }
    range = p_scrollbar->max - p_scrollbar->min;
    if (range <= 0 || p_scrollbar->value <= p_scrollbar->min) {
        pos = 0;
    } else if (p_scrollbar->value >= p_scrollbar->max) {
        pos = 1;
    } else {
        pos = p_scrollbar->value - p_scrollbar->min;
    }

    if (p_scrollbar->vertical) {
        thumb_size = lv_obj_get_height(p_scrollbar->p_root) / 4;
        if (thumb_size < 12) {
            thumb_size = 12;
        }
        if (thumb_size > lv_obj_get_height(p_scrollbar->p_root)) {
            thumb_size = lv_obj_get_height(p_scrollbar->p_root);
        }
        lv_obj_set_size(p_scrollbar->p_thumb, lv_pct(100), thumb_size);
        span = lv_obj_get_height(p_scrollbar->p_root) - thumb_size;
        if (span < 0) {
            span = 0;
        }
        lv_obj_align(p_scrollbar->p_thumb, LV_ALIGN_TOP_MID, 0,
                     (range <= 0) ? 0 : (span * pos) / range);
    } else {
        thumb_size = lv_obj_get_width(p_scrollbar->p_root) / 4;
        if (thumb_size < 12) {
            thumb_size = 12;
        }
        if (thumb_size > lv_obj_get_width(p_scrollbar->p_root)) {
            thumb_size = lv_obj_get_width(p_scrollbar->p_root);
        }
        lv_obj_set_size(p_scrollbar->p_thumb, thumb_size, lv_pct(100));
        span = lv_obj_get_width(p_scrollbar->p_root) - thumb_size;
        if (span < 0) {
            span = 0;
        }
        lv_obj_align(p_scrollbar->p_thumb, LV_ALIGN_LEFT_MID,
                     (range <= 0) ? 0 : (span * pos) / range, 0);
    }
}

err_t ui_comp_scrollbar_init(ui_comp_scrollbar_t *p_scrollbar, lv_obj_t *p_parent,
                             const ui_comp_scrollbar_cfg_t *p_cfg)
{
    if (p_scrollbar == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    if (p_cfg->min >= p_cfg->max) {
        return ERR_INVALID_PARAM;
    }
    p_scrollbar->p_root = lv_obj_create(p_parent);
    if (p_scrollbar->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_scrollbar->p_thumb = lv_obj_create(p_scrollbar->p_root);
    if (p_scrollbar->p_thumb == NULL) {
        lv_obj_del(p_scrollbar->p_root);
        p_scrollbar->p_root = NULL;
        return ERR_NO_MEM;
    }
    p_scrollbar->vertical = p_cfg->vertical;
    p_scrollbar->min = p_cfg->min;
    p_scrollbar->max = p_cfg->max;
    p_scrollbar->value = p_cfg->value;
    lv_obj_remove_style_all(p_scrollbar->p_root);
    lv_obj_add_style(p_scrollbar->p_root, ui_theme_style(UI_STYLE_SLIDER_TRACK),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_scrollbar->p_root,
                    (p_cfg->width == 0) ? (p_cfg->vertical ? 8 : 160) : p_cfg->width,
                    (p_cfg->height == 0) ? (p_cfg->vertical ? 120 : 8) : p_cfg->height);
    lv_obj_clear_flag(p_scrollbar->p_root, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_remove_style_all(p_scrollbar->p_thumb);
    lv_obj_add_style(p_scrollbar->p_thumb, ui_theme_style(UI_STYLE_SLIDER_INDICATOR),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(p_scrollbar->p_thumb, LV_RADIUS_CIRCLE, 0);
    lv_obj_clear_flag(p_scrollbar->p_thumb, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_update_layout(p_scrollbar->p_root);
    ui_comp_scrollbar_update_thumb(p_scrollbar);
    return ERR_OK;
}

void ui_comp_scrollbar_destroy(ui_comp_scrollbar_t *p_scrollbar)
{
    if (p_scrollbar == NULL) {
        return;
    }
    if (p_scrollbar->p_root != NULL) {
        lv_obj_del(p_scrollbar->p_root);
        p_scrollbar->p_root = NULL;
    }
    p_scrollbar->p_thumb = NULL;
}

void ui_comp_scrollbar_set_value(ui_comp_scrollbar_t *p_scrollbar, int32_t value)
{
    if (p_scrollbar == NULL || p_scrollbar->p_root == NULL) {
        return;
    }
    if (value < p_scrollbar->min) {
        value = p_scrollbar->min;
    }
    if (value > p_scrollbar->max) {
        value = p_scrollbar->max;
    }
    p_scrollbar->value = value;
    ui_comp_scrollbar_update_thumb(p_scrollbar);
}

int32_t ui_comp_scrollbar_get_value(const ui_comp_scrollbar_t *p_scrollbar)
{
    if (p_scrollbar == NULL) {
        return 0;
    }
    return p_scrollbar->value;
}
