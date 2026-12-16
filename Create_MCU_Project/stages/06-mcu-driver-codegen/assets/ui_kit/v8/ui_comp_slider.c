/**
 * @file    ui_comp_slider.c
 * @brief   LVGL v8 滑块组件（lv_slider）
 */
#include "ui_comp_slider.h"
#include "ui_theme.h"

static void ui_comp_slider_event_cb(lv_event_t *p_event)
{
    ui_comp_slider_t *p_slider;

    p_slider = (ui_comp_slider_t *)lv_event_get_user_data(p_event);
    if (p_slider != NULL && p_slider->cb != NULL) {
        p_slider->cb(p_slider, p_slider->p_ctx);
    }
}

err_t ui_comp_slider_init(ui_comp_slider_t *p_slider, lv_obj_t *p_parent,
                          const ui_comp_slider_cfg_t *p_cfg)
{
    int32_t width;
    int32_t height;

    if (p_slider == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    if (p_cfg->min >= p_cfg->max) {
        return ERR_INVALID_PARAM;
    }

    p_slider->p_root = lv_slider_create(p_parent);
    if (p_slider->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_slider->p_root);
    lv_obj_add_style(p_slider->p_root, ui_theme_style(UI_STYLE_SLIDER_TRACK),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(p_slider->p_root, ui_theme_style(UI_STYLE_SLIDER_INDICATOR),
                     LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_add_style(p_slider->p_root, ui_theme_style(UI_STYLE_SLIDER_KNOB),
                     LV_PART_KNOB | LV_STATE_DEFAULT);

    width = (p_cfg->width == 0) ? 160 : p_cfg->width;
    height = (p_cfg->height == 0) ? 16 : p_cfg->height;
    lv_obj_set_size(p_slider->p_root, width, height);
    lv_obj_clear_flag(p_slider->p_root, LV_OBJ_FLAG_SCROLLABLE);
    lv_slider_set_range(p_slider->p_root, p_cfg->min, p_cfg->max);
    lv_slider_set_value(p_slider->p_root, p_cfg->value, LV_ANIM_OFF);

    p_slider->cb = p_cfg->cb;
    p_slider->p_ctx = p_cfg->p_ctx;
    if (p_cfg->cb != NULL) {
        lv_obj_add_event_cb(p_slider->p_root, ui_comp_slider_event_cb,
                            LV_EVENT_VALUE_CHANGED, p_slider);
    }
    return ERR_OK;
}

void ui_comp_slider_destroy(ui_comp_slider_t *p_slider)
{
    if (p_slider == NULL) {
        return;
    }
    if (p_slider->p_root != NULL) {
        lv_obj_del(p_slider->p_root);
        p_slider->p_root = NULL;
    }
    p_slider->cb = NULL;
    p_slider->p_ctx = NULL;
}

void ui_comp_slider_set_value(ui_comp_slider_t *p_slider, int32_t value)
{
    if (p_slider == NULL || p_slider->p_root == NULL) {
        return;
    }
    lv_slider_set_value(p_slider->p_root, value, LV_ANIM_OFF);
}

int32_t ui_comp_slider_get_value(const ui_comp_slider_t *p_slider)
{
    if (p_slider == NULL || p_slider->p_root == NULL) {
        return 0;
    }
    return lv_slider_get_value(p_slider->p_root);
}
