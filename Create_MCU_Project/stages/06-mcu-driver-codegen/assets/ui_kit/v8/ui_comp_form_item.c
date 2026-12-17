/**
 * @file    ui_comp_form_item.c
 * @brief   LVGL v8 表单项
 */
#include "ui_comp_form_item.h"
#include "ui_theme.h"

static lv_obj_t *ui_comp_form_item_label(lv_obj_t *p_parent, const char *p_text,
                                          ui_style_id_t style_id)
{
    lv_obj_t *p_label;

    p_label = lv_label_create(p_parent);
    if (p_label == NULL) {
        return NULL;
    }
    lv_obj_remove_style_all(p_label);
    lv_obj_add_style(p_label, ui_theme_style(style_id),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_label, (p_text == NULL) ? "" : p_text);
    return p_label;
}

err_t ui_comp_form_item_init(ui_comp_form_item_t *p_item, lv_obj_t *p_parent,
                             const ui_comp_form_item_cfg_t *p_cfg)
{
    if (p_item == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_item->p_root = lv_obj_create(p_parent);
    if (p_item->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_item->p_label = NULL;
    p_item->p_body = NULL;
    p_item->p_error = NULL;
    lv_obj_remove_style_all(p_item->p_root);
    lv_obj_add_style(p_item->p_root, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_item->p_root, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_item->p_root, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(p_item->p_root, p_cfg->gap, 0);
    lv_obj_clear_flag(p_item->p_root, LV_OBJ_FLAG_SCROLLABLE);

    if (p_cfg->p_label != NULL) {
        p_item->p_label = ui_comp_form_item_label(p_item->p_root, p_cfg->p_label,
                                                   UI_STYLE_LABEL_SMALL_MUTED);
        if (p_item->p_label == NULL) {
            ui_comp_form_item_destroy(p_item);
            return ERR_NO_MEM;
        }
    }

    p_item->p_body = lv_obj_create(p_item->p_root);
    if (p_item->p_body == NULL) {
        ui_comp_form_item_destroy(p_item);
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_item->p_body);
    lv_obj_add_style(p_item->p_body, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_item->p_body, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_clear_flag(p_item->p_body, LV_OBJ_FLAG_SCROLLABLE);

    p_item->p_error = ui_comp_form_item_label(p_item->p_root, p_cfg->p_error,
                                               UI_STYLE_LABEL_SMALL_DANGER);
    if (p_item->p_error == NULL) {
        ui_comp_form_item_destroy(p_item);
        return ERR_NO_MEM;
    }
    if (p_cfg->p_error == NULL) {
        lv_obj_add_flag(p_item->p_error, LV_OBJ_FLAG_HIDDEN);
    }
    return ERR_OK;
}

void ui_comp_form_item_destroy(ui_comp_form_item_t *p_item)
{
    if (p_item == NULL) {
        return;
    }
    if (p_item->p_root != NULL) {
        lv_obj_del(p_item->p_root);
        p_item->p_root = NULL;
    }
    p_item->p_label = NULL;
    p_item->p_body = NULL;
    p_item->p_error = NULL;
}

void ui_comp_form_item_set_label(ui_comp_form_item_t *p_item, const char *p_label)
{
    if (p_item == NULL || p_item->p_label == NULL) {
        return;
    }
    lv_label_set_text(p_item->p_label, (p_label == NULL) ? "" : p_label);
}

void ui_comp_form_item_set_error(ui_comp_form_item_t *p_item, const char *p_error)
{
    if (p_item == NULL || p_item->p_error == NULL) {
        return;
    }
    lv_label_set_text(p_item->p_error, (p_error == NULL) ? "" : p_error);
    if (p_error == NULL || p_error[0] == '\0') {
        lv_obj_add_flag(p_item->p_error, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_clear_flag(p_item->p_error, LV_OBJ_FLAG_HIDDEN);
    }
}
