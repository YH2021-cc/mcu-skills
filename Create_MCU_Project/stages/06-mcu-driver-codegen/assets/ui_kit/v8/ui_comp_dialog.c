/**
 * @file    ui_comp_dialog.c
 * @brief   LVGL v8 弹窗组件（确认/取消）
 */
#include "ui_comp_dialog.h"
#include "ui_theme.h"

static void ui_comp_dialog_action_cb(ui_comp_button_t *p_button, void *p_ctx)
{
    ui_comp_dialog_t *p_dialog;

    (void)p_button;
    p_dialog = (ui_comp_dialog_t *)p_ctx;
    if (p_dialog != NULL && p_dialog->cb != NULL) {
        p_dialog->cb(p_dialog, UI_COMP_DIALOG_ACTION_CONFIRM, p_dialog->p_ctx);
    }
}

static void ui_comp_dialog_cancel_cb(ui_comp_button_t *p_button, void *p_ctx)
{
    ui_comp_dialog_t *p_dialog;

    (void)p_button;
    p_dialog = (ui_comp_dialog_t *)p_ctx;
    if (p_dialog != NULL && p_dialog->cb != NULL) {
        p_dialog->cb(p_dialog, UI_COMP_DIALOG_ACTION_CANCEL, p_dialog->p_ctx);
    }
}

err_t ui_comp_dialog_init(ui_comp_dialog_t *p_dialog, lv_obj_t *p_parent,
                          const ui_comp_dialog_cfg_t *p_cfg)
{
    lv_obj_t *p_row;
    lv_obj_t *p_label;
    lv_obj_t *p_message;
    lv_style_t *p_style;
    ui_comp_button_cfg_t button_cfg;
    int32_t width;

    if (p_dialog == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }

    p_dialog->p_root = lv_obj_create(p_parent);
    if (p_dialog->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_dialog->p_root);
    lv_obj_add_style(p_dialog->p_root, ui_theme_style(UI_STYLE_OVERLAY),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_dialog->p_root, lv_pct(100), lv_pct(100));
    lv_obj_add_flag(p_dialog->p_root, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(p_dialog->p_root, LV_OBJ_FLAG_SCROLLABLE);

    p_dialog->p_card = lv_obj_create(p_dialog->p_root);
    if (p_dialog->p_card == NULL) {
        lv_obj_del(p_dialog->p_root);
        p_dialog->p_root = NULL;
        return ERR_NO_MEM;
    }
    width = (p_cfg->width == 0) ? 240 : p_cfg->width;
    lv_obj_remove_style_all(p_dialog->p_card);
    lv_obj_add_style(p_dialog->p_card, ui_theme_style(UI_STYLE_DIALOG),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_dialog->p_card, width, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_dialog->p_card, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(p_dialog->p_card, 8, 0);
    lv_obj_clear_flag(p_dialog->p_card, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_center(p_dialog->p_card);

    p_label = lv_label_create(p_dialog->p_card);
    p_message = lv_label_create(p_dialog->p_card);
    if (p_label == NULL || p_message == NULL) {
        lv_obj_del(p_dialog->p_root);
        p_dialog->p_root = NULL;
        p_dialog->p_card = NULL;
        return ERR_NO_MEM;
    }

    lv_obj_remove_style_all(p_label);
    p_style = ui_theme_style(UI_STYLE_LABEL_BODY);
    lv_obj_add_style(p_label, p_style, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_label, (p_cfg->p_title == NULL) ? "" : p_cfg->p_title);

    lv_obj_remove_style_all(p_message);
    p_style = ui_theme_style(UI_STYLE_LABEL_SMALL_MUTED);
    lv_obj_add_style(p_message, p_style, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_width(p_message, lv_pct(100));
    lv_label_set_long_mode(p_message, LV_LABEL_LONG_WRAP);
    lv_label_set_text(p_message, (p_cfg->p_message == NULL) ? "" : p_cfg->p_message);

    p_row = lv_obj_create(p_dialog->p_card);
    if (p_row == NULL) {
        lv_obj_del(p_dialog->p_root);
        p_dialog->p_root = NULL;
        p_dialog->p_card = NULL;
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_row);
    lv_obj_add_style(p_row, ui_theme_style(UI_STYLE_PLAIN), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_row, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_row, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_column(p_row, 8, 0);
    lv_obj_clear_flag(p_row, LV_OBJ_FLAG_SCROLLABLE);

    button_cfg.variant = UI_COMP_BUTTON_SECONDARY;
    button_cfg.p_text = (p_cfg->p_cancel_text == NULL) ? "取消" : p_cfg->p_cancel_text;
    button_cfg.width = 0;
    button_cfg.height = 36;
    button_cfg.cb = ui_comp_dialog_cancel_cb;
    button_cfg.p_ctx = p_dialog;
    if (ui_comp_button_init(&p_dialog->cancel, p_row, &button_cfg) != ERR_OK) {
        lv_obj_del(p_dialog->p_root);
        p_dialog->p_root = NULL;
        p_dialog->p_card = NULL;
        return ERR_NO_MEM;
    }
    lv_obj_set_flex_grow(p_dialog->cancel.p_root, 1);

    button_cfg.variant = UI_COMP_BUTTON_PRIMARY;
    button_cfg.p_text = (p_cfg->p_confirm_text == NULL) ? "确认" : p_cfg->p_confirm_text;
    button_cfg.height = 36;
    button_cfg.cb = ui_comp_dialog_action_cb;
    button_cfg.p_ctx = p_dialog;
    if (ui_comp_button_init(&p_dialog->confirm, p_row, &button_cfg) != ERR_OK) {
        lv_obj_del(p_dialog->p_root);
        p_dialog->p_root = NULL;
        p_dialog->p_card = NULL;
        p_dialog->cancel.p_root = NULL;
        return ERR_NO_MEM;
    }
    lv_obj_set_flex_grow(p_dialog->confirm.p_root, 1);

    p_dialog->cb = p_cfg->cb;
    p_dialog->p_ctx = p_cfg->p_ctx;
    return ERR_OK;
}

void ui_comp_dialog_destroy(ui_comp_dialog_t *p_dialog)
{
    if (p_dialog == NULL) {
        return;
    }
    if (p_dialog->p_root != NULL) {
        lv_obj_del(p_dialog->p_root);
        p_dialog->p_root = NULL;
    }
    p_dialog->p_card = NULL;
    p_dialog->cancel.p_root = NULL;
    p_dialog->cancel.p_label = NULL;
    p_dialog->confirm.p_root = NULL;
    p_dialog->confirm.p_label = NULL;
    p_dialog->cb = NULL;
    p_dialog->p_ctx = NULL;
}
