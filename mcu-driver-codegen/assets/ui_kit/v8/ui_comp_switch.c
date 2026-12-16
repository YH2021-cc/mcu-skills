/**
 * @file    ui_comp_switch.c
 * @brief   LVGL v8 开关组件（lv_switch）
 */
#include "ui_comp_switch.h"
#include "ui_theme.h"

static void ui_comp_switch_event_cb(lv_event_t *p_event)
{
    ui_comp_switch_t *p_switch;

    p_switch = (ui_comp_switch_t *)lv_event_get_user_data(p_event);
    if (p_switch != NULL && p_switch->cb != NULL) {
        p_switch->cb(p_switch, p_switch->p_ctx);
    }
}

err_t ui_comp_switch_init(ui_comp_switch_t *p_switch, lv_obj_t *p_parent,
                          const ui_comp_switch_cfg_t *p_cfg)
{
    int32_t width;
    int32_t height;

    if (p_switch == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }

    p_switch->p_root = lv_switch_create(p_parent);
    if (p_switch->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_switch->p_root);
    lv_obj_add_style(p_switch->p_root, ui_theme_style(UI_STYLE_SWITCH_TRACK),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(p_switch->p_root, ui_theme_style(UI_STYLE_SWITCH_INDICATOR),
                     LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_add_style(p_switch->p_root, ui_theme_style(UI_STYLE_SWITCH_KNOB),
                     LV_PART_KNOB | LV_STATE_DEFAULT);

    width = (p_cfg->width == 0) ? 56 : p_cfg->width;
    height = (p_cfg->height == 0) ? 30 : p_cfg->height;
    lv_obj_set_size(p_switch->p_root, width, height);
    lv_obj_clear_flag(p_switch->p_root, LV_OBJ_FLAG_SCROLLABLE);
    if (p_cfg->checked) {
        lv_obj_add_state(p_switch->p_root, LV_STATE_CHECKED);
    }

    p_switch->cb = p_cfg->cb;
    p_switch->p_ctx = p_cfg->p_ctx;
    if (p_cfg->cb != NULL) {
        lv_obj_add_event_cb(p_switch->p_root, ui_comp_switch_event_cb,
                            LV_EVENT_VALUE_CHANGED, p_switch);
    }
    return ERR_OK;
}

void ui_comp_switch_destroy(ui_comp_switch_t *p_switch)
{
    if (p_switch == NULL) {
        return;
    }
    if (p_switch->p_root != NULL) {
        lv_obj_del(p_switch->p_root);
        p_switch->p_root = NULL;
    }
    p_switch->cb = NULL;
    p_switch->p_ctx = NULL;
}

void ui_comp_switch_set_checked(ui_comp_switch_t *p_switch, bool checked)
{
    if (p_switch == NULL || p_switch->p_root == NULL) {
        return;
    }
    if (checked) {
        lv_obj_add_state(p_switch->p_root, LV_STATE_CHECKED);
    } else {
        lv_obj_clear_state(p_switch->p_root, LV_STATE_CHECKED);
    }
}

bool ui_comp_switch_get_checked(const ui_comp_switch_t *p_switch)
{
    if (p_switch == NULL || p_switch->p_root == NULL) {
        return false;
    }
    return lv_obj_has_state(p_switch->p_root, LV_STATE_CHECKED);
}
