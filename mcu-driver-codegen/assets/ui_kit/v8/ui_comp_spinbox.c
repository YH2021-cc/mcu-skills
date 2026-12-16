/**
 * @file    ui_comp_spinbox.c
 * @brief   LVGL v8 数值输入组件（lv_spinbox）
 */
#include "ui_comp_spinbox.h"
#include "ui_theme.h"

static void ui_comp_spinbox_event_cb(lv_event_t *p_event)
{
    ui_comp_spinbox_t *p_spinbox;

    p_spinbox = (ui_comp_spinbox_t *)lv_event_get_user_data(p_event);
    if (p_spinbox != NULL && p_spinbox->cb != NULL) {
        p_spinbox->cb(p_spinbox, p_spinbox->p_ctx);
    }
}

err_t ui_comp_spinbox_init(ui_comp_spinbox_t *p_spinbox, lv_obj_t *p_parent,
                           const ui_comp_spinbox_cfg_t *p_cfg)
{
    uint8_t digits;

    if (p_spinbox == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    if (p_cfg->min >= p_cfg->max) {
        return ERR_INVALID_PARAM;
    }

    p_spinbox->p_root = lv_spinbox_create(p_parent);
    if (p_spinbox->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_spinbox->p_root);
    lv_obj_add_style(p_spinbox->p_root, ui_theme_style(UI_STYLE_SPINBOX),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(p_spinbox->p_root, ui_theme_style(UI_STYLE_SPINBOX_CURSOR),
                     LV_PART_CURSOR | LV_STATE_DEFAULT);
    lv_obj_set_size(p_spinbox->p_root, (p_cfg->width == 0) ? 120 : p_cfg->width,
                    (p_cfg->height == 0) ? 44 : p_cfg->height);
    lv_obj_clear_flag(p_spinbox->p_root, LV_OBJ_FLAG_SCROLLABLE);

    digits = (p_cfg->digits == 0U) ? 3U : p_cfg->digits;
    lv_spinbox_set_digit_format(p_spinbox->p_root, digits, p_cfg->separator);
    lv_spinbox_set_step(p_spinbox->p_root, (p_cfg->step == 0U) ? 1U : p_cfg->step);
    lv_spinbox_set_range(p_spinbox->p_root, p_cfg->min, p_cfg->max);
    lv_spinbox_set_value(p_spinbox->p_root, p_cfg->value);

    p_spinbox->cb = p_cfg->cb;
    p_spinbox->p_ctx = p_cfg->p_ctx;
    if (p_cfg->cb != NULL) {
        lv_obj_add_event_cb(p_spinbox->p_root, ui_comp_spinbox_event_cb,
                            LV_EVENT_VALUE_CHANGED, p_spinbox);
    }
    return ERR_OK;
}

void ui_comp_spinbox_destroy(ui_comp_spinbox_t *p_spinbox)
{
    if (p_spinbox == NULL) {
        return;
    }
    if (p_spinbox->p_root != NULL) {
        lv_obj_del(p_spinbox->p_root);
        p_spinbox->p_root = NULL;
    }
    p_spinbox->cb = NULL;
    p_spinbox->p_ctx = NULL;
}

void ui_comp_spinbox_set_value(ui_comp_spinbox_t *p_spinbox, int32_t value)
{
    if (p_spinbox == NULL || p_spinbox->p_root == NULL) {
        return;
    }
    lv_spinbox_set_value(p_spinbox->p_root, value);
}

int32_t ui_comp_spinbox_get_value(const ui_comp_spinbox_t *p_spinbox)
{
    if (p_spinbox == NULL || p_spinbox->p_root == NULL) {
        return 0;
    }
    return lv_spinbox_get_value(p_spinbox->p_root);
}
