/**
 * @file    ui_comp_collapse.c
 * @brief   LVGL v8 折叠面板
 */
#include "ui_comp_collapse.h"
#include "ui_theme.h"

static void ui_comp_collapse_header_cb(ui_comp_button_t *p_button, void *p_ctx)
{
    ui_comp_collapse_t *p_collapse;

    (void)p_button;
    p_collapse = (ui_comp_collapse_t *)p_ctx;
    if (p_collapse == NULL) {
        return;
    }
    ui_comp_collapse_set_expanded(p_collapse, !p_collapse->expanded);
    if (p_collapse->cb != NULL) {
        p_collapse->cb(p_collapse, p_collapse->expanded, p_collapse->p_ctx);
    }
}

err_t ui_comp_collapse_init(ui_comp_collapse_t *p_collapse, lv_obj_t *p_parent,
                            const ui_comp_collapse_cfg_t *p_cfg)
{
    ui_comp_button_cfg_t button_cfg = {0};

    if (p_collapse == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_collapse->p_root = lv_obj_create(p_parent);
    if (p_collapse->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_collapse->p_body = NULL;
    p_collapse->header.p_root = NULL;
    p_collapse->expanded = p_cfg->expanded;
    p_collapse->cb = p_cfg->cb;
    p_collapse->p_ctx = p_cfg->p_ctx;
    lv_obj_remove_style_all(p_collapse->p_root);
    lv_obj_add_style(p_collapse->p_root, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_collapse->p_root, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_collapse->p_root, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(p_collapse->p_root, 4, 0);
    lv_obj_clear_flag(p_collapse->p_root, LV_OBJ_FLAG_SCROLLABLE);

    button_cfg.p_text = (p_cfg->p_title == NULL) ? "" : p_cfg->p_title;
    button_cfg.variant = UI_COMP_BUTTON_SECONDARY;
    button_cfg.width = lv_pct(100);
    button_cfg.height = 40;
    button_cfg.cb = ui_comp_collapse_header_cb;
    button_cfg.p_ctx = p_collapse;
    if (ui_comp_button_init(&p_collapse->header, p_collapse->p_root,
                            &button_cfg) != ERR_OK) {
        ui_comp_collapse_destroy(p_collapse);
        return ERR_NO_MEM;
    }
    p_collapse->p_body = lv_label_create(p_collapse->p_root);
    if (p_collapse->p_body == NULL) {
        ui_comp_collapse_destroy(p_collapse);
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_collapse->p_body);
    lv_obj_add_style(p_collapse->p_body, ui_theme_style(UI_STYLE_LABEL_BODY_MUTED),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_collapse->p_body, (p_cfg->p_text == NULL) ? "" : p_cfg->p_text);
    lv_label_set_long_mode(p_collapse->p_body, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(p_collapse->p_body, lv_pct(100));
    ui_comp_collapse_set_expanded(p_collapse, p_cfg->expanded);
    return ERR_OK;
}

void ui_comp_collapse_destroy(ui_comp_collapse_t *p_collapse)
{
    if (p_collapse == NULL) {
        return;
    }
    if (p_collapse->p_root != NULL) {
        lv_obj_del(p_collapse->p_root);
        p_collapse->p_root = NULL;
    }
    p_collapse->p_body = NULL;
    p_collapse->header.p_root = NULL;
    p_collapse->cb = NULL;
    p_collapse->p_ctx = NULL;
}

void ui_comp_collapse_set_expanded(ui_comp_collapse_t *p_collapse, bool expanded)
{
    if (p_collapse == NULL || p_collapse->p_body == NULL) {
        return;
    }
    p_collapse->expanded = expanded;
    if (expanded) {
        lv_obj_clear_flag(p_collapse->p_body, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_add_flag(p_collapse->p_body, LV_OBJ_FLAG_HIDDEN);
    }
}
