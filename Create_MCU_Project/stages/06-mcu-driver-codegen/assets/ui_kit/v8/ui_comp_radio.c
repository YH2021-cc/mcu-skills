/**
 * @file    ui_comp_radio.c
 * @brief   LVGL v8 单选框
 */
#include "ui_comp_radio.h"
#include "ui_theme.h"

static void ui_comp_radio_event_cb(lv_event_t *p_event)
{
    ui_comp_radio_t *p_radio;

    p_radio = (ui_comp_radio_t *)lv_event_get_user_data(p_event);
    if (p_radio != NULL && p_radio->cb != NULL) {
        p_radio->cb(p_radio, p_radio->p_ctx);
    }
}

err_t ui_comp_radio_init(ui_comp_radio_t *p_radio, lv_obj_t *p_parent,
                         const ui_comp_radio_cfg_t *p_cfg)
{
    if (p_radio == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_radio->p_root = lv_checkbox_create(p_parent);
    if (p_radio->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_radio->p_root);
    lv_obj_add_style(p_radio->p_root, ui_theme_style(UI_STYLE_LABEL_BODY),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(p_radio->p_root, ui_theme_style(UI_STYLE_CHECKBOX_BOX),
                     LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_add_style(p_radio->p_root, ui_theme_style(UI_STYLE_CHECKBOX_BOX_CHECKED),
                     LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_radius(p_radio->p_root, LV_RADIUS_CIRCLE,
                            LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(p_radio->p_root, LV_RADIUS_CIRCLE,
                            LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_pad_column(p_radio->p_root, 8, 0);
    lv_obj_clear_flag(p_radio->p_root, LV_OBJ_FLAG_SCROLLABLE);
    lv_checkbox_set_text(p_radio->p_root, (p_cfg->p_text == NULL) ? "" : p_cfg->p_text);
    if (p_cfg->checked) {
        lv_obj_add_state(p_radio->p_root, LV_STATE_CHECKED);
    }
    p_radio->cb = p_cfg->cb;
    p_radio->p_ctx = p_cfg->p_ctx;
    if (p_cfg->cb != NULL) {
        lv_obj_add_event_cb(p_radio->p_root, ui_comp_radio_event_cb,
                            LV_EVENT_VALUE_CHANGED, p_radio);
    }
    return ERR_OK;
}

void ui_comp_radio_destroy(ui_comp_radio_t *p_radio)
{
    if (p_radio == NULL) {
        return;
    }
    if (p_radio->p_root != NULL) {
        lv_obj_del(p_radio->p_root);
        p_radio->p_root = NULL;
    }
    p_radio->cb = NULL;
    p_radio->p_ctx = NULL;
}

void ui_comp_radio_set_checked(ui_comp_radio_t *p_radio, bool checked)
{
    if (p_radio == NULL || p_radio->p_root == NULL) {
        return;
    }
    if (checked) {
        lv_obj_add_state(p_radio->p_root, LV_STATE_CHECKED);
    } else {
        lv_obj_clear_state(p_radio->p_root, LV_STATE_CHECKED);
    }
}

bool ui_comp_radio_get_checked(const ui_comp_radio_t *p_radio)
{
    if (p_radio == NULL || p_radio->p_root == NULL) {
        return false;
    }
    return lv_obj_has_state(p_radio->p_root, LV_STATE_CHECKED);
}

void ui_comp_radio_set_text(ui_comp_radio_t *p_radio, const char *p_text)
{
    if (p_radio == NULL || p_radio->p_root == NULL) {
        return;
    }
    lv_checkbox_set_text(p_radio->p_root, (p_text == NULL) ? "" : p_text);
}
