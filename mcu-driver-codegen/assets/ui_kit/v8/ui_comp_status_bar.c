/**
 * @file    ui_comp_status_bar.c
 * @brief   LVGL v8 状态栏组件
 */
#include "ui_comp_status_bar.h"
#include "ui_theme.h"

err_t ui_comp_status_bar_init(ui_comp_status_bar_t *p_bar, lv_obj_t *p_parent,
                              const ui_comp_status_bar_cfg_t *p_cfg)
{
    lv_style_t *p_style;

    if (p_bar == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }

    p_bar->p_root = lv_obj_create(p_parent);
    if (p_bar->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_bar->p_root);
    p_style = ui_theme_style(UI_STYLE_BAR);
    lv_obj_add_style(p_bar->p_root, p_style, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_bar->p_root, lv_pct(100), 32);
    lv_obj_set_flex_flow(p_bar->p_root, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(p_bar->p_root, LV_FLEX_ALIGN_SPACE_BETWEEN,
                          LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_clear_flag(p_bar->p_root, LV_OBJ_FLAG_SCROLLABLE);

    p_bar->p_left = lv_label_create(p_bar->p_root);
    p_bar->p_right = lv_label_create(p_bar->p_root);
    if (p_bar->p_left == NULL || p_bar->p_right == NULL) {
        lv_obj_del(p_bar->p_root);
        p_bar->p_root = NULL;
        p_bar->p_left = NULL;
        p_bar->p_right = NULL;
        return ERR_NO_MEM;
    }

    lv_obj_remove_style_all(p_bar->p_left);
    p_style = ui_theme_style(UI_STYLE_LABEL_BODY);
    lv_obj_add_style(p_bar->p_left, p_style, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_bar->p_left, (p_cfg->p_left == NULL) ? "" : p_cfg->p_left);

    lv_obj_remove_style_all(p_bar->p_right);
    p_style = ui_theme_style(UI_STYLE_LABEL_SMALL_MUTED);
    lv_obj_add_style(p_bar->p_right, p_style, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_bar->p_right, (p_cfg->p_right == NULL) ? "" : p_cfg->p_right);

    return ERR_OK;
}

void ui_comp_status_bar_destroy(ui_comp_status_bar_t *p_bar)
{
    if (p_bar == NULL) {
        return;
    }
    if (p_bar->p_root != NULL) {
        lv_obj_del(p_bar->p_root);
        p_bar->p_root = NULL;
    }
    p_bar->p_left = NULL;
    p_bar->p_right = NULL;
}
