/**
 * @file    ui_comp_drawer.c
 * @brief   LVGL v8 侧边抽屉
 */
#include "ui_comp_drawer.h"
#include "ui_theme.h"

err_t ui_comp_drawer_init(ui_comp_drawer_t *p_drawer, lv_obj_t *p_parent,
                          const ui_comp_drawer_cfg_t *p_cfg)
{
    if (p_drawer == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_drawer->p_root = lv_obj_create(p_parent);
    if (p_drawer->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_drawer->p_panel = NULL;
    p_drawer->p_title = NULL;
    p_drawer->p_text = NULL;
    p_drawer->p_body = NULL;
    p_drawer->visible = false;
    lv_obj_remove_style_all(p_drawer->p_root);
    lv_obj_add_style(p_drawer->p_root, ui_theme_style(UI_STYLE_OVERLAY),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_drawer->p_root, lv_pct(100), lv_pct(100));
    lv_obj_clear_flag(p_drawer->p_root, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(p_drawer->p_root, LV_OBJ_FLAG_HIDDEN);

    p_drawer->p_panel = lv_obj_create(p_drawer->p_root);
    if (p_drawer->p_panel == NULL) {
        ui_comp_drawer_destroy(p_drawer);
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_drawer->p_panel);
    lv_obj_add_style(p_drawer->p_panel, ui_theme_style(UI_STYLE_DIALOG),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_drawer->p_panel,
                    (p_cfg->width == 0) ? 260 : p_cfg->width, lv_pct(100));
    lv_obj_align(p_drawer->p_panel,
                 (p_cfg->side == UI_COMP_DRAWER_LEFT) ? LV_ALIGN_LEFT_MID
                                                      : LV_ALIGN_RIGHT_MID,
                 0, 0);
    lv_obj_set_flex_flow(p_drawer->p_panel, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(p_drawer->p_panel, 6, 0);
    lv_obj_clear_flag(p_drawer->p_panel, LV_OBJ_FLAG_SCROLLABLE);

    p_drawer->p_title = lv_label_create(p_drawer->p_panel);
    p_drawer->p_text = lv_label_create(p_drawer->p_panel);
    p_drawer->p_body = lv_obj_create(p_drawer->p_panel);
    if (p_drawer->p_title == NULL || p_drawer->p_text == NULL ||
        p_drawer->p_body == NULL) {
        ui_comp_drawer_destroy(p_drawer);
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_drawer->p_title);
    lv_obj_add_style(p_drawer->p_title, ui_theme_style(UI_STYLE_LABEL_TITLE),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_drawer->p_title, (p_cfg->p_title == NULL) ? "" : p_cfg->p_title);
    lv_obj_remove_style_all(p_drawer->p_text);
    lv_obj_add_style(p_drawer->p_text, ui_theme_style(UI_STYLE_LABEL_BODY_MUTED),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_drawer->p_text, (p_cfg->p_text == NULL) ? "" : p_cfg->p_text);
    lv_label_set_long_mode(p_drawer->p_text, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(p_drawer->p_text, lv_pct(100));
    lv_obj_remove_style_all(p_drawer->p_body);
    lv_obj_add_style(p_drawer->p_body, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_width(p_drawer->p_body, lv_pct(100));
    lv_obj_set_flex_grow(p_drawer->p_body, 1);
    lv_obj_clear_flag(p_drawer->p_body, LV_OBJ_FLAG_SCROLLABLE);
    return ERR_OK;
}

void ui_comp_drawer_destroy(ui_comp_drawer_t *p_drawer)
{
    if (p_drawer == NULL) {
        return;
    }
    if (p_drawer->p_root != NULL) {
        lv_obj_del(p_drawer->p_root);
        p_drawer->p_root = NULL;
    }
    p_drawer->p_panel = NULL;
    p_drawer->p_title = NULL;
    p_drawer->p_text = NULL;
    p_drawer->p_body = NULL;
    p_drawer->visible = false;
}

void ui_comp_drawer_show(ui_comp_drawer_t *p_drawer)
{
    if (p_drawer == NULL || p_drawer->p_root == NULL) {
        return;
    }
    lv_obj_clear_flag(p_drawer->p_root, LV_OBJ_FLAG_HIDDEN);
    p_drawer->visible = true;
    lv_obj_move_foreground(p_drawer->p_root);
}

void ui_comp_drawer_hide(ui_comp_drawer_t *p_drawer)
{
    if (p_drawer == NULL || p_drawer->p_root == NULL) {
        return;
    }
    lv_obj_add_flag(p_drawer->p_root, LV_OBJ_FLAG_HIDDEN);
    p_drawer->visible = false;
}
