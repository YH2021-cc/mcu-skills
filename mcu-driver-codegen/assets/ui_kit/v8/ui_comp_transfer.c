/**
 * @file    ui_comp_transfer.c
 * @brief   LVGL v8 穿梭框
 */
#include "ui_comp_transfer.h"
#include "ui_theme.h"

static void ui_comp_transfer_move_right(ui_comp_button_t *p_button, void *p_ctx)
{
    ui_comp_transfer_t *p_transfer;
    uint32_t i;

    (void)p_button;
    p_transfer = (ui_comp_transfer_t *)p_ctx;
    if (p_transfer == NULL) {
        return;
    }
    for (i = 0U; i < p_transfer->count; i++) {
        if (!p_transfer->moved[i] &&
            ui_comp_checkbox_get_checked(&p_transfer->left[i])) {
            p_transfer->moved[i] = true;
            ui_comp_checkbox_set_checked(&p_transfer->left[i], false);
            ui_comp_checkbox_set_checked(&p_transfer->right[i], false);
            lv_obj_add_flag(p_transfer->left[i].p_root, LV_OBJ_FLAG_HIDDEN);
            lv_obj_clear_flag(p_transfer->right[i].p_root, LV_OBJ_FLAG_HIDDEN);
            if (p_transfer->cb != NULL) {
                p_transfer->cb(p_transfer, i, true, p_transfer->p_ctx);
            }
        }
    }
}

static void ui_comp_transfer_move_left(ui_comp_button_t *p_button, void *p_ctx)
{
    ui_comp_transfer_t *p_transfer;
    uint32_t i;

    (void)p_button;
    p_transfer = (ui_comp_transfer_t *)p_ctx;
    if (p_transfer == NULL) {
        return;
    }
    for (i = 0U; i < p_transfer->count; i++) {
        if (p_transfer->moved[i] &&
            ui_comp_checkbox_get_checked(&p_transfer->right[i])) {
            p_transfer->moved[i] = false;
            ui_comp_checkbox_set_checked(&p_transfer->right[i], false);
            ui_comp_checkbox_set_checked(&p_transfer->left[i], false);
            lv_obj_add_flag(p_transfer->right[i].p_root, LV_OBJ_FLAG_HIDDEN);
            lv_obj_clear_flag(p_transfer->left[i].p_root, LV_OBJ_FLAG_HIDDEN);
            if (p_transfer->cb != NULL) {
                p_transfer->cb(p_transfer, i, false, p_transfer->p_ctx);
            }
        }
    }
}

err_t ui_comp_transfer_init(ui_comp_transfer_t *p_transfer, lv_obj_t *p_parent,
                            const ui_comp_transfer_cfg_t *p_cfg)
{
    uint32_t i;
    lv_obj_t *p_buttons;
    ui_comp_checkbox_cfg_t checkbox_cfg = {0};
    ui_comp_button_cfg_t button_cfg = {0};

    if (p_transfer == NULL || p_parent == NULL || p_cfg == NULL ||
        p_cfg->pp_items == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    if (p_cfg->count > UI_COMP_TRANSFER_MAX_ITEMS) {
        return ERR_INVALID_PARAM;
    }
    p_transfer->p_root = lv_obj_create(p_parent);
    if (p_transfer->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_transfer->p_left = NULL;
    p_transfer->p_right = NULL;
    p_transfer->p_buttons = NULL;
    p_transfer->add.p_root = NULL;
    p_transfer->remove.p_root = NULL;
    p_transfer->count = p_cfg->count;
    p_transfer->cb = p_cfg->cb;
    p_transfer->p_ctx = p_cfg->p_ctx;
    lv_obj_remove_style_all(p_transfer->p_root);
    lv_obj_add_style(p_transfer->p_root, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_transfer->p_root, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_transfer->p_root, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_column(p_transfer->p_root, 6, 0);
    lv_obj_clear_flag(p_transfer->p_root, LV_OBJ_FLAG_SCROLLABLE);

    p_transfer->p_left = lv_obj_create(p_transfer->p_root);
    p_transfer->p_buttons = lv_obj_create(p_transfer->p_root);
    p_transfer->p_right = lv_obj_create(p_transfer->p_root);
    if (p_transfer->p_left == NULL || p_transfer->p_buttons == NULL ||
        p_transfer->p_right == NULL) {
        ui_comp_transfer_destroy(p_transfer);
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_transfer->p_left);
    lv_obj_remove_style_all(p_transfer->p_right);
    lv_obj_add_style(p_transfer->p_left, ui_theme_style(UI_STYLE_LIST),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(p_transfer->p_right, ui_theme_style(UI_STYLE_LIST),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_transfer->p_left, 130, 160);
    lv_obj_set_size(p_transfer->p_right, 130, 160);
    lv_obj_set_flex_flow(p_transfer->p_left, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_flow(p_transfer->p_right, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(p_transfer->p_left, 2, 0);
    lv_obj_set_style_pad_row(p_transfer->p_right, 2, 0);
    lv_obj_clear_flag(p_transfer->p_left, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(p_transfer->p_right, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_remove_style_all(p_transfer->p_buttons);
    lv_obj_add_style(p_transfer->p_buttons, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_transfer->p_buttons, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_transfer->p_buttons, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(p_transfer->p_buttons, 6, 0);
    lv_obj_clear_flag(p_transfer->p_buttons, LV_OBJ_FLAG_SCROLLABLE);

    button_cfg.p_text = ">";
    button_cfg.variant = UI_COMP_BUTTON_SECONDARY;
    button_cfg.width = 44;
    button_cfg.height = 40;
    button_cfg.cb = ui_comp_transfer_move_right;
    button_cfg.p_ctx = p_transfer;
    if (ui_comp_button_init(&p_transfer->add, p_transfer->p_buttons, &button_cfg) != ERR_OK) {
        ui_comp_transfer_destroy(p_transfer);
        return ERR_NO_MEM;
    }
    button_cfg.p_text = "<";
    button_cfg.cb = ui_comp_transfer_move_left;
    if (ui_comp_button_init(&p_transfer->remove, p_transfer->p_buttons, &button_cfg) != ERR_OK) {
        ui_comp_transfer_destroy(p_transfer);
        return ERR_NO_MEM;
    }

    for (i = 0U; i < p_transfer->count; i++) {
        p_transfer->moved[i] = false;
        checkbox_cfg.p_text = p_cfg->pp_items[i];
        checkbox_cfg.checked = false;
        if (ui_comp_checkbox_init(&p_transfer->left[i], p_transfer->p_left,
                                  &checkbox_cfg) != ERR_OK) {
            ui_comp_transfer_destroy(p_transfer);
            return ERR_NO_MEM;
        }
        if (ui_comp_checkbox_init(&p_transfer->right[i], p_transfer->p_right,
                                  &checkbox_cfg) != ERR_OK) {
            ui_comp_transfer_destroy(p_transfer);
            return ERR_NO_MEM;
        }
        lv_obj_add_flag(p_transfer->right[i].p_root, LV_OBJ_FLAG_HIDDEN);
    }
    return ERR_OK;
}

void ui_comp_transfer_destroy(ui_comp_transfer_t *p_transfer)
{
    if (p_transfer == NULL) {
        return;
    }
    if (p_transfer->p_root != NULL) {
        lv_obj_del(p_transfer->p_root);
        p_transfer->p_root = NULL;
    }
    p_transfer->p_left = NULL;
    p_transfer->p_right = NULL;
    p_transfer->p_buttons = NULL;
    p_transfer->add.p_root = NULL;
    p_transfer->remove.p_root = NULL;
    p_transfer->count = 0U;
    p_transfer->cb = NULL;
    p_transfer->p_ctx = NULL;
}
