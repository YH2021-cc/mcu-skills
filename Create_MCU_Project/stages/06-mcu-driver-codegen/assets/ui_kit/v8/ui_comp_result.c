/**
 * @file    ui_comp_result.c
 * @brief   LVGL v8 结果页
 */
#include "ui_comp_result.h"
#include "ui_theme.h"

static void ui_comp_result_action_cb(ui_comp_button_t *p_button, void *p_ctx)
{
    ui_comp_result_t *p_result;

    (void)p_button;
    p_result = (ui_comp_result_t *)p_ctx;
    if (p_result != NULL && p_result->cb != NULL) {
        p_result->cb(p_result, p_result->p_ctx);
    }
}

err_t ui_comp_result_init(ui_comp_result_t *p_result, lv_obj_t *p_parent,
                          const ui_comp_result_cfg_t *p_cfg)
{
    lv_obj_t *p_title;
    lv_obj_t *p_desc;
    ui_comp_button_cfg_t button_cfg;

    if (p_result == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_result->p_root = lv_obj_create(p_parent);
    if (p_result->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_result->action.p_root = NULL;
    p_result->cb = p_cfg->cb;
    p_result->p_ctx = p_cfg->p_ctx;
    lv_obj_remove_style_all(p_result->p_root);
    lv_obj_add_style(p_result->p_root, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_result->p_root, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_result->p_root, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(p_result->p_root, 8, 0);
    lv_obj_set_flex_align(p_result->p_root, LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_clear_flag(p_result->p_root, LV_OBJ_FLAG_SCROLLABLE);

    p_title = lv_label_create(p_result->p_root);
    p_desc = lv_label_create(p_result->p_root);
    if (p_title == NULL || p_desc == NULL) {
        ui_comp_result_destroy(p_result);
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_title);
    lv_obj_add_style(p_title, ui_theme_style(UI_STYLE_LABEL_TITLE),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_title, (p_cfg->p_title == NULL) ? "" : p_cfg->p_title);
    lv_obj_remove_style_all(p_desc);
    lv_obj_add_style(p_desc, ui_theme_style(UI_STYLE_LABEL_BODY_MUTED),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_desc, (p_cfg->p_description == NULL) ? "" : p_cfg->p_description);
    lv_label_set_long_mode(p_desc, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(p_desc, lv_pct(100));
    lv_obj_set_style_text_align(p_desc, LV_TEXT_ALIGN_CENTER, 0);

    if (p_cfg->p_action_text != NULL) {
        button_cfg.p_text = p_cfg->p_action_text;
        button_cfg.variant = UI_COMP_BUTTON_SECONDARY;
        button_cfg.width = 140;
        button_cfg.height = 40;
        button_cfg.cb = ui_comp_result_action_cb;
        button_cfg.p_ctx = p_result;
        if (ui_comp_button_init(&p_result->action, p_result->p_root,
                                &button_cfg) != ERR_OK) {
            ui_comp_result_destroy(p_result);
            return ERR_NO_MEM;
        }
    }
    return ERR_OK;
}

void ui_comp_result_destroy(ui_comp_result_t *p_result)
{
    if (p_result == NULL) {
        return;
    }
    if (p_result->p_root != NULL) {
        lv_obj_del(p_result->p_root);
        p_result->p_root = NULL;
    }
    p_result->action.p_root = NULL;
    p_result->action.p_label = NULL;
    p_result->cb = NULL;
    p_result->p_ctx = NULL;
}
