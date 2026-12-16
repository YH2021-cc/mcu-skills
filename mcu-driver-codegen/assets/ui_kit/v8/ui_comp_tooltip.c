/**
 * @file    ui_comp_tooltip.c
 * @brief   LVGL v8 提示气泡组件
 */
#include "ui_comp_tooltip.h"
#include "ui_theme.h"

err_t ui_comp_tooltip_init(ui_comp_tooltip_t *p_tooltip, lv_obj_t *p_parent,
                           const ui_comp_tooltip_cfg_t *p_cfg)
{
    if (p_tooltip == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }

    p_tooltip->p_root = lv_obj_create(p_parent);
    if (p_tooltip->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_tooltip->p_root);
    lv_obj_add_style(p_tooltip->p_root, ui_theme_style(UI_STYLE_CARD),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_tooltip->p_root, (p_cfg->width == 0) ? 160 : p_cfg->width,
                    (p_cfg->height == 0) ? 36 : p_cfg->height);
    lv_obj_set_flex_flow(p_tooltip->p_root, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(p_tooltip->p_root, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);
    lv_obj_clear_flag(p_tooltip->p_root, LV_OBJ_FLAG_SCROLLABLE);

    p_tooltip->p_label = lv_label_create(p_tooltip->p_root);
    if (p_tooltip->p_label == NULL) {
        lv_obj_del(p_tooltip->p_root);
        p_tooltip->p_root = NULL;
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_tooltip->p_label);
    lv_obj_add_style(p_tooltip->p_label, ui_theme_style(UI_STYLE_LABEL_SMALL_MUTED),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_tooltip->p_label, (p_cfg->p_text == NULL) ? "" : p_cfg->p_text);
    if (!p_cfg->visible) {
        lv_obj_add_flag(p_tooltip->p_root, LV_OBJ_FLAG_HIDDEN);
    }
    return ERR_OK;
}

void ui_comp_tooltip_destroy(ui_comp_tooltip_t *p_tooltip)
{
    if (p_tooltip == NULL) {
        return;
    }
    if (p_tooltip->p_root != NULL) {
        lv_obj_del(p_tooltip->p_root);
        p_tooltip->p_root = NULL;
    }
    p_tooltip->p_label = NULL;
}

void ui_comp_tooltip_show(ui_comp_tooltip_t *p_tooltip)
{
    if (p_tooltip == NULL || p_tooltip->p_root == NULL) {
        return;
    }
    lv_obj_clear_flag(p_tooltip->p_root, LV_OBJ_FLAG_HIDDEN);
}

void ui_comp_tooltip_hide(ui_comp_tooltip_t *p_tooltip)
{
    if (p_tooltip == NULL || p_tooltip->p_root == NULL) {
        return;
    }
    lv_obj_add_flag(p_tooltip->p_root, LV_OBJ_FLAG_HIDDEN);
}

void ui_comp_tooltip_set_text(ui_comp_tooltip_t *p_tooltip, const char *p_text)
{
    if (p_tooltip == NULL || p_tooltip->p_label == NULL) {
        return;
    }
    lv_label_set_text(p_tooltip->p_label, (p_text == NULL) ? "" : p_text);
}
