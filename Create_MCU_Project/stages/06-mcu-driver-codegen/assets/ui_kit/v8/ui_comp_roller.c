/**
 * @file    ui_comp_roller.c
 * @brief   LVGL v8 滚轮选择组件（lv_roller）
 */
#include "ui_comp_roller.h"
#include "ui_theme.h"

static void ui_comp_roller_event_cb(lv_event_t *p_event)
{
    ui_comp_roller_t *p_roller;

    p_roller = (ui_comp_roller_t *)lv_event_get_user_data(p_event);
    if (p_roller != NULL && p_roller->cb != NULL) {
        p_roller->cb(p_roller, p_roller->p_ctx);
    }
}

err_t ui_comp_roller_init(ui_comp_roller_t *p_roller, lv_obj_t *p_parent,
                          const ui_comp_roller_cfg_t *p_cfg)
{
    uint16_t rows;

    if (p_roller == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }

    p_roller->p_root = lv_roller_create(p_parent);
    if (p_roller->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_roller->p_root);
    lv_obj_add_style(p_roller->p_root, ui_theme_style(UI_STYLE_ROLLER),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(p_roller->p_root, ui_theme_style(UI_STYLE_ROLLER_SELECTED),
                     LV_PART_SELECTED | LV_STATE_DEFAULT);
    lv_obj_add_style(p_roller->p_root, ui_theme_style(UI_STYLE_BUTTON_FOCUS),
                     LV_PART_MAIN | LV_STATE_FOCUSED);
    lv_obj_set_size(p_roller->p_root, (p_cfg->width == 0) ? 120 : p_cfg->width,
                    (p_cfg->height == 0) ? 80 : p_cfg->height);

    lv_roller_set_options(p_roller->p_root,
                          (p_cfg->p_options == NULL) ? "" : p_cfg->p_options,
                          LV_ROLLER_MODE_NORMAL);
    rows = (p_cfg->visible_rows == 0U) ? 3U : p_cfg->visible_rows;
    lv_roller_set_visible_row_count(p_roller->p_root, rows);
    lv_roller_set_selected(p_roller->p_root, p_cfg->selected, LV_ANIM_OFF);

    p_roller->cb = p_cfg->cb;
    p_roller->p_ctx = p_cfg->p_ctx;
    if (p_cfg->cb != NULL) {
        lv_obj_add_event_cb(p_roller->p_root, ui_comp_roller_event_cb,
                            LV_EVENT_VALUE_CHANGED, p_roller);
    }
    return ERR_OK;
}

void ui_comp_roller_destroy(ui_comp_roller_t *p_roller)
{
    if (p_roller == NULL) {
        return;
    }
    if (p_roller->p_root != NULL) {
        lv_obj_del(p_roller->p_root);
        p_roller->p_root = NULL;
    }
    p_roller->cb = NULL;
    p_roller->p_ctx = NULL;
}

void ui_comp_roller_set_selected(ui_comp_roller_t *p_roller, uint16_t selected)
{
    if (p_roller == NULL || p_roller->p_root == NULL) {
        return;
    }
    lv_roller_set_selected(p_roller->p_root, selected, LV_ANIM_OFF);
}

uint16_t ui_comp_roller_get_selected(const ui_comp_roller_t *p_roller)
{
    if (p_roller == NULL || p_roller->p_root == NULL) {
        return 0U;
    }
    return lv_roller_get_selected(p_roller->p_root);
}
