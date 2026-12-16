/**
 * @file    ui_comp_empty.c
 * @brief   LVGL v8 空状态组件
 */
#include "ui_comp_empty.h"
#include "ui_theme.h"

static void ui_comp_empty_action_cb(ui_comp_button_t *p_button, void *p_ctx)
{
    ui_comp_empty_t *p_empty;

    (void)p_button;
    p_empty = (ui_comp_empty_t *)p_ctx;
    if (p_empty != NULL && p_empty->cb != NULL) {
        p_empty->cb(p_empty, p_empty->p_ctx);
    }
}

err_t ui_comp_empty_init(ui_comp_empty_t *p_empty, lv_obj_t *p_parent,
                         const ui_comp_empty_cfg_t *p_cfg)
{
    ui_comp_button_cfg_t button_cfg;

    if (p_empty == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }

    p_empty->p_root = lv_obj_create(p_parent);
    if (p_empty->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_empty->action.p_root = NULL;
    p_empty->cb = p_cfg->cb;
    p_empty->p_ctx = p_cfg->p_ctx;

    lv_obj_remove_style_all(p_empty->p_root);
    lv_obj_add_style(p_empty->p_root, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_empty->p_root, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_empty->p_root, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(p_empty->p_root, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_row(p_empty->p_root, 8, 0);
    lv_obj_clear_flag(p_empty->p_root, LV_OBJ_FLAG_SCROLLABLE);

    p_empty->p_title = lv_label_create(p_empty->p_root);
    p_empty->p_message = lv_label_create(p_empty->p_root);
    if (p_empty->p_title == NULL || p_empty->p_message == NULL) {
        lv_obj_del(p_empty->p_root);
        p_empty->p_root = NULL;
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_empty->p_title);
    lv_obj_add_style(p_empty->p_title, ui_theme_style(UI_STYLE_LABEL_TITLE),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_empty->p_title, (p_cfg->p_title == NULL) ? "" : p_cfg->p_title);

    lv_obj_remove_style_all(p_empty->p_message);
    lv_obj_add_style(p_empty->p_message, ui_theme_style(UI_STYLE_LABEL_SMALL_MUTED),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_width(p_empty->p_message, lv_pct(100));
    lv_obj_set_style_text_align(p_empty->p_message, LV_TEXT_ALIGN_CENTER, 0);
    lv_label_set_long_mode(p_empty->p_message, LV_LABEL_LONG_WRAP);
    lv_label_set_text(p_empty->p_message, (p_cfg->p_message == NULL) ? "" : p_cfg->p_message);

    if (p_cfg->p_action_text != NULL) {
        button_cfg.p_text = p_cfg->p_action_text;
        button_cfg.variant = UI_COMP_BUTTON_SECONDARY;
        button_cfg.width = 120;
        button_cfg.height = 44;
        button_cfg.cb = ui_comp_empty_action_cb;
        button_cfg.p_ctx = p_empty;
        if (ui_comp_button_init(&p_empty->action, p_empty->p_root, &button_cfg) != ERR_OK) {
            lv_obj_del(p_empty->p_root);
            p_empty->p_root = NULL;
            p_empty->p_title = NULL;
            p_empty->p_message = NULL;
            return ERR_NO_MEM;
        }
    }
    return ERR_OK;
}

void ui_comp_empty_destroy(ui_comp_empty_t *p_empty)
{
    if (p_empty == NULL) {
        return;
    }
    if (p_empty->p_root != NULL) {
        lv_obj_del(p_empty->p_root);
        p_empty->p_root = NULL;
    }
    p_empty->p_title = NULL;
    p_empty->p_message = NULL;
    p_empty->action.p_root = NULL;
    p_empty->action.p_label = NULL;
    p_empty->cb = NULL;
    p_empty->p_ctx = NULL;
}
