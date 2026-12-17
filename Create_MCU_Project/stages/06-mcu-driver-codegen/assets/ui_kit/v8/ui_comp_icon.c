/**
 * @file    ui_comp_icon.c
 * @brief   LVGL v8 图标组件
 */
#include "ui_comp_icon.h"
#include "ui_theme.h"

err_t ui_comp_icon_init(ui_comp_icon_t *p_icon, lv_obj_t *p_parent,
                        const ui_comp_icon_cfg_t *p_cfg)
{
    if (p_icon == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_icon->p_root = lv_label_create(p_parent);
    if (p_icon->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_icon->p_root);
    lv_obj_add_style(p_icon->p_root, ui_theme_style(UI_STYLE_LABEL_BODY),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_icon->p_root, (p_cfg->p_symbol == NULL) ? "" : p_cfg->p_symbol);
    lv_obj_set_size(p_icon->p_root, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    return ERR_OK;
}

void ui_comp_icon_destroy(ui_comp_icon_t *p_icon)
{
    if (p_icon == NULL) {
        return;
    }
    if (p_icon->p_root != NULL) {
        lv_obj_del(p_icon->p_root);
        p_icon->p_root = NULL;
    }
}

void ui_comp_icon_set_symbol(ui_comp_icon_t *p_icon, const char *p_symbol)
{
    if (p_icon == NULL || p_icon->p_root == NULL) {
        return;
    }
    lv_label_set_text(p_icon->p_root, (p_symbol == NULL) ? "" : p_symbol);
}
