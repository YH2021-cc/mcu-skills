/**
 * @file    ui_comp_checkbox.c
 * @brief   LVGL v8 复选组件（lv_checkbox）
 */
#include "ui_comp_checkbox.h"
#include "ui_theme.h"

static void ui_comp_checkbox_event_cb(lv_event_t *p_event)
{
    ui_comp_checkbox_t *p_checkbox;

    p_checkbox = (ui_comp_checkbox_t *)lv_event_get_user_data(p_event);
    if (p_checkbox != NULL && p_checkbox->cb != NULL) {
        p_checkbox->cb(p_checkbox, p_checkbox->p_ctx);
    }
}

err_t ui_comp_checkbox_init(ui_comp_checkbox_t *p_checkbox, lv_obj_t *p_parent,
                            const ui_comp_checkbox_cfg_t *p_cfg)
{
    if (p_checkbox == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }

    p_checkbox->p_root = lv_checkbox_create(p_parent);
    if (p_checkbox->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_checkbox->p_root);
    lv_obj_add_style(p_checkbox->p_root, ui_theme_style(UI_STYLE_LABEL_BODY),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(p_checkbox->p_root, ui_theme_style(UI_STYLE_CHECKBOX_BOX),
                     LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_add_style(p_checkbox->p_root, ui_theme_style(UI_STYLE_CHECKBOX_BOX_CHECKED),
                     LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_pad_column(p_checkbox->p_root, 8, 0);
    lv_obj_clear_flag(p_checkbox->p_root, LV_OBJ_FLAG_SCROLLABLE);
    lv_checkbox_set_text(p_checkbox->p_root, (p_cfg->p_text == NULL) ? "" : p_cfg->p_text);
    if (p_cfg->checked) {
        lv_obj_add_state(p_checkbox->p_root, LV_STATE_CHECKED);
    }

    p_checkbox->cb = p_cfg->cb;
    p_checkbox->p_ctx = p_cfg->p_ctx;
    if (p_cfg->cb != NULL) {
        lv_obj_add_event_cb(p_checkbox->p_root, ui_comp_checkbox_event_cb,
                            LV_EVENT_VALUE_CHANGED, p_checkbox);
    }
    return ERR_OK;
}

void ui_comp_checkbox_destroy(ui_comp_checkbox_t *p_checkbox)
{
    if (p_checkbox == NULL) {
        return;
    }
    if (p_checkbox->p_root != NULL) {
        lv_obj_del(p_checkbox->p_root);
        p_checkbox->p_root = NULL;
    }
    p_checkbox->cb = NULL;
    p_checkbox->p_ctx = NULL;
}

void ui_comp_checkbox_set_checked(ui_comp_checkbox_t *p_checkbox, bool checked)
{
    if (p_checkbox == NULL || p_checkbox->p_root == NULL) {
        return;
    }
    if (checked) {
        lv_obj_add_state(p_checkbox->p_root, LV_STATE_CHECKED);
    } else {
        lv_obj_clear_state(p_checkbox->p_root, LV_STATE_CHECKED);
    }
}

bool ui_comp_checkbox_get_checked(const ui_comp_checkbox_t *p_checkbox)
{
    if (p_checkbox == NULL || p_checkbox->p_root == NULL) {
        return false;
    }
    return lv_obj_has_state(p_checkbox->p_root, LV_STATE_CHECKED);
}

void ui_comp_checkbox_set_text(ui_comp_checkbox_t *p_checkbox, const char *p_text)
{
    if (p_checkbox == NULL || p_checkbox->p_root == NULL) {
        return;
    }
    lv_checkbox_set_text(p_checkbox->p_root, (p_text == NULL) ? "" : p_text);
}
