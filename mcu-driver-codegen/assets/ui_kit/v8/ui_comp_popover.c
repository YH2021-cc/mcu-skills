/**
 * @file    ui_comp_popover.c
 * @brief   LVGL v8 浮层
 */
#include "ui_comp_popover.h"
#include "ui_theme.h"

err_t ui_comp_popover_init(ui_comp_popover_t *p_popover, lv_obj_t *p_parent,
                           const ui_comp_popover_cfg_t *p_cfg)
{
    if (p_popover == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_popover->p_root = lv_obj_create(p_parent);
    if (p_popover->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_popover->p_label = NULL;
    p_popover->visible = false;
    lv_obj_remove_style_all(p_popover->p_root);
    lv_obj_add_style(p_popover->p_root, ui_theme_style(UI_STYLE_DIALOG),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_popover->p_root,
                    (p_cfg->width == 0) ? 200 : p_cfg->width,
                    (p_cfg->height == 0) ? LV_SIZE_CONTENT : p_cfg->height);
    lv_obj_clear_flag(p_popover->p_root, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(p_popover->p_root, LV_OBJ_FLAG_HIDDEN);

    p_popover->p_label = lv_label_create(p_popover->p_root);
    if (p_popover->p_label == NULL) {
        lv_obj_del(p_popover->p_root);
        p_popover->p_root = NULL;
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_popover->p_label);
    lv_obj_add_style(p_popover->p_label, ui_theme_style(UI_STYLE_LABEL_BODY),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_popover->p_label, (p_cfg->p_text == NULL) ? "" : p_cfg->p_text);
    lv_label_set_long_mode(p_popover->p_label, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(p_popover->p_label, lv_pct(100));
    return ERR_OK;
}

void ui_comp_popover_destroy(ui_comp_popover_t *p_popover)
{
    if (p_popover == NULL) {
        return;
    }
    if (p_popover->p_root != NULL) {
        lv_obj_del(p_popover->p_root);
        p_popover->p_root = NULL;
    }
    p_popover->p_label = NULL;
    p_popover->visible = false;
}

void ui_comp_popover_show(ui_comp_popover_t *p_popover)
{
    if (p_popover == NULL || p_popover->p_root == NULL) {
        return;
    }
    lv_obj_clear_flag(p_popover->p_root, LV_OBJ_FLAG_HIDDEN);
    p_popover->visible = true;
    lv_obj_move_foreground(p_popover->p_root);
}

void ui_comp_popover_hide(ui_comp_popover_t *p_popover)
{
    if (p_popover == NULL || p_popover->p_root == NULL) {
        return;
    }
    lv_obj_add_flag(p_popover->p_root, LV_OBJ_FLAG_HIDDEN);
    p_popover->visible = false;
}

void ui_comp_popover_set_text(ui_comp_popover_t *p_popover, const char *p_text)
{
    if (p_popover == NULL || p_popover->p_label == NULL) {
        return;
    }
    lv_label_set_text(p_popover->p_label, (p_text == NULL) ? "" : p_text);
}
