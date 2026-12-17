/**
 * @file    ui_comp_popconfirm.c
 * @brief   LVGL v8 气泡确认
 */
#include "ui_comp_popconfirm.h"
#include "ui_theme.h"

static void ui_comp_popconfirm_action_cb(ui_comp_button_t *p_button, void *p_ctx)
{
    ui_comp_popconfirm_t *p_popconfirm;

    (void)p_button;
    p_popconfirm = (ui_comp_popconfirm_t *)p_ctx;
    if (p_popconfirm == NULL) {
        return;
    }
    ui_comp_popconfirm_hide(p_popconfirm);
    if (p_popconfirm->cb != NULL) {
        p_popconfirm->cb(p_popconfirm, p_button == &p_popconfirm->confirm,
                         p_popconfirm->p_ctx);
    }
}

err_t ui_comp_popconfirm_init(ui_comp_popconfirm_t *p_popconfirm, lv_obj_t *p_parent,
                              const ui_comp_popconfirm_cfg_t *p_cfg)
{
    lv_obj_t *p_buttons;
    ui_comp_button_cfg_t button_cfg;

    if (p_popconfirm == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_popconfirm->p_root = lv_obj_create(p_parent);
    if (p_popconfirm->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_popconfirm->p_label = NULL;
    p_popconfirm->confirm.p_root = NULL;
    p_popconfirm->cancel.p_root = NULL;
    p_popconfirm->cb = p_cfg->cb;
    p_popconfirm->p_ctx = p_cfg->p_ctx;
    p_popconfirm->visible = false;
    lv_obj_remove_style_all(p_popconfirm->p_root);
    lv_obj_add_style(p_popconfirm->p_root, ui_theme_style(UI_STYLE_DIALOG),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_popconfirm->p_root,
                    (p_cfg->width == 0) ? 220 : p_cfg->width, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_popconfirm->p_root, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(p_popconfirm->p_root, 8, 0);
    lv_obj_clear_flag(p_popconfirm->p_root, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(p_popconfirm->p_root, LV_OBJ_FLAG_HIDDEN);

    p_popconfirm->p_label = lv_label_create(p_popconfirm->p_root);
    p_buttons = lv_obj_create(p_popconfirm->p_root);
    if (p_popconfirm->p_label == NULL || p_buttons == NULL) {
        ui_comp_popconfirm_destroy(p_popconfirm);
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_popconfirm->p_label);
    lv_obj_add_style(p_popconfirm->p_label, ui_theme_style(UI_STYLE_LABEL_BODY),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_popconfirm->p_label, (p_cfg->p_text == NULL) ? "" : p_cfg->p_text);
    lv_label_set_long_mode(p_popconfirm->p_label, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(p_popconfirm->p_label, lv_pct(100));
    lv_obj_remove_style_all(p_buttons);
    lv_obj_add_style(p_buttons, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_buttons, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_buttons, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(p_buttons, LV_FLEX_ALIGN_END, LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(p_buttons, 6, 0);
    lv_obj_clear_flag(p_buttons, LV_OBJ_FLAG_SCROLLABLE);

    button_cfg.p_text = (p_cfg->p_cancel_text == NULL) ? "Cancel" : p_cfg->p_cancel_text;
    button_cfg.variant = UI_COMP_BUTTON_SECONDARY;
    button_cfg.width = 80;
    button_cfg.height = 36;
    button_cfg.cb = ui_comp_popconfirm_action_cb;
    button_cfg.p_ctx = p_popconfirm;
    if (ui_comp_button_init(&p_popconfirm->cancel, p_buttons, &button_cfg) != ERR_OK) {
        ui_comp_popconfirm_destroy(p_popconfirm);
        return ERR_NO_MEM;
    }
    button_cfg.p_text = (p_cfg->p_confirm_text == NULL) ? "OK" : p_cfg->p_confirm_text;
    button_cfg.variant = UI_COMP_BUTTON_PRIMARY;
    if (ui_comp_button_init(&p_popconfirm->confirm, p_buttons, &button_cfg) != ERR_OK) {
        ui_comp_popconfirm_destroy(p_popconfirm);
        return ERR_NO_MEM;
    }
    return ERR_OK;
}

void ui_comp_popconfirm_destroy(ui_comp_popconfirm_t *p_popconfirm)
{
    if (p_popconfirm == NULL) {
        return;
    }
    if (p_popconfirm->p_root != NULL) {
        lv_obj_del(p_popconfirm->p_root);
        p_popconfirm->p_root = NULL;
    }
    p_popconfirm->p_label = NULL;
    p_popconfirm->confirm.p_root = NULL;
    p_popconfirm->cancel.p_root = NULL;
    p_popconfirm->confirm.p_label = NULL;
    p_popconfirm->cancel.p_label = NULL;
    p_popconfirm->cb = NULL;
    p_popconfirm->p_ctx = NULL;
    p_popconfirm->visible = false;
}

void ui_comp_popconfirm_show(ui_comp_popconfirm_t *p_popconfirm)
{
    if (p_popconfirm == NULL || p_popconfirm->p_root == NULL) {
        return;
    }
    lv_obj_clear_flag(p_popconfirm->p_root, LV_OBJ_FLAG_HIDDEN);
    p_popconfirm->visible = true;
    lv_obj_move_foreground(p_popconfirm->p_root);
}

void ui_comp_popconfirm_hide(ui_comp_popconfirm_t *p_popconfirm)
{
    if (p_popconfirm == NULL || p_popconfirm->p_root == NULL) {
        return;
    }
    lv_obj_add_flag(p_popconfirm->p_root, LV_OBJ_FLAG_HIDDEN);
    p_popconfirm->visible = false;
}
