/**
 * @file    ui_comp_dropdown.c
 * @brief   LVGL v8 下拉选择组件（lv_dropdown）
 */
#include "ui_comp_dropdown.h"
#include "ui_theme.h"

static void ui_comp_dropdown_event_cb(lv_event_t *p_event)
{
    ui_comp_dropdown_t *p_dropdown;

    p_dropdown = (ui_comp_dropdown_t *)lv_event_get_user_data(p_event);
    if (p_dropdown != NULL && p_dropdown->cb != NULL) {
        p_dropdown->cb(p_dropdown, p_dropdown->p_ctx);
    }
}

static void ui_comp_dropdown_style_list(lv_obj_t *p_dropdown)
{
    lv_obj_t *p_list;

    p_list = lv_dropdown_get_list(p_dropdown);
    if (p_list == NULL) {
        lv_dropdown_open(p_dropdown);
        p_list = lv_dropdown_get_list(p_dropdown);
        lv_dropdown_close(p_dropdown);
    }
    if (p_list == NULL) {
        return;
    }

    lv_obj_add_style(p_list, ui_theme_style(UI_STYLE_DROPDOWN_LIST),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(p_list, ui_theme_style(UI_STYLE_DROPDOWN_SELECTED),
                     LV_PART_SELECTED | LV_STATE_CHECKED);
}

err_t ui_comp_dropdown_init(ui_comp_dropdown_t *p_dropdown, lv_obj_t *p_parent,
                            const ui_comp_dropdown_cfg_t *p_cfg)
{
    int32_t width;
    int32_t height;

    if (p_dropdown == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }

    p_dropdown->p_root = lv_dropdown_create(p_parent);
    if (p_dropdown->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_dropdown->p_root);
    lv_obj_add_style(p_dropdown->p_root, ui_theme_style(UI_STYLE_DROPDOWN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(p_dropdown->p_root, ui_theme_style(UI_STYLE_LABEL_BODY_MUTED),
                     LV_PART_INDICATOR | LV_STATE_DEFAULT);

    width = (p_cfg->width == 0) ? 160 : p_cfg->width;
    height = (p_cfg->height == 0) ? 44 : p_cfg->height;
    lv_obj_set_size(p_dropdown->p_root, width, height);
    lv_obj_clear_flag(p_dropdown->p_root, LV_OBJ_FLAG_SCROLLABLE);
    lv_dropdown_set_options(p_dropdown->p_root,
                            (p_cfg->p_options == NULL) ? "" : p_cfg->p_options);
    lv_dropdown_set_selected(p_dropdown->p_root, p_cfg->selected);
    ui_comp_dropdown_style_list(p_dropdown->p_root);

    p_dropdown->cb = p_cfg->cb;
    p_dropdown->p_ctx = p_cfg->p_ctx;
    if (p_cfg->cb != NULL) {
        lv_obj_add_event_cb(p_dropdown->p_root, ui_comp_dropdown_event_cb,
                            LV_EVENT_VALUE_CHANGED, p_dropdown);
    }
    return ERR_OK;
}

void ui_comp_dropdown_destroy(ui_comp_dropdown_t *p_dropdown)
{
    if (p_dropdown == NULL) {
        return;
    }
    if (p_dropdown->p_root != NULL) {
        lv_obj_del(p_dropdown->p_root);
        p_dropdown->p_root = NULL;
    }
    p_dropdown->cb = NULL;
    p_dropdown->p_ctx = NULL;
}

void ui_comp_dropdown_set_selected(ui_comp_dropdown_t *p_dropdown, uint32_t selected)
{
    if (p_dropdown == NULL || p_dropdown->p_root == NULL) {
        return;
    }
    lv_dropdown_set_selected(p_dropdown->p_root, selected);
}

uint32_t ui_comp_dropdown_get_selected(const ui_comp_dropdown_t *p_dropdown)
{
    if (p_dropdown == NULL || p_dropdown->p_root == NULL) {
        return 0;
    }
    return (uint32_t)lv_dropdown_get_selected(p_dropdown->p_root);
}
