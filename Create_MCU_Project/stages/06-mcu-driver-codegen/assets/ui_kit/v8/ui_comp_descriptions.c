/**
 * @file    ui_comp_descriptions.c
 * @brief   LVGL v8 描述列表
 */
#include "ui_comp_descriptions.h"
#include "ui_theme.h"

err_t ui_comp_descriptions_init(ui_comp_descriptions_t *p_descriptions,
                                lv_obj_t *p_parent,
                                const ui_comp_descriptions_cfg_t *p_cfg)
{
    uint32_t columns;
    uint32_t i;

    if (p_descriptions == NULL || p_parent == NULL || p_cfg == NULL ||
        p_cfg->p_items == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    columns = (p_cfg->columns == 0U) ? 1U : p_cfg->columns;
    if (columns > 4U) {
        columns = 4U;
    }
    p_descriptions->p_root = lv_obj_create(p_parent);
    if (p_descriptions->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_descriptions->p_root);
    lv_obj_add_style(p_descriptions->p_root, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_descriptions->p_root, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_descriptions->p_root, LV_FLEX_FLOW_ROW_WRAP);
    lv_obj_set_style_pad_column(p_descriptions->p_root, 8, 0);
    lv_obj_set_style_pad_row(p_descriptions->p_root, 6, 0);
    lv_obj_clear_flag(p_descriptions->p_root, LV_OBJ_FLAG_SCROLLABLE);

    for (i = 0U; i < p_cfg->count; i++) {
        lv_obj_t *p_row = lv_obj_create(p_descriptions->p_root);
        lv_obj_t *p_label;
        lv_obj_t *p_value;
        if (p_row == NULL) {
            ui_comp_descriptions_destroy(p_descriptions);
            return ERR_NO_MEM;
        }
        lv_obj_remove_style_all(p_row);
        lv_obj_add_style(p_row, ui_theme_style(UI_STYLE_PLAIN),
                         LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_size(p_row, lv_pct((int32_t)(100U / columns)), LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(p_row, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(p_row, 6, 0);
        lv_obj_clear_flag(p_row, LV_OBJ_FLAG_SCROLLABLE);

        p_label = lv_label_create(p_row);
        p_value = lv_label_create(p_row);
        if (p_label == NULL || p_value == NULL) {
            ui_comp_descriptions_destroy(p_descriptions);
            return ERR_NO_MEM;
        }
        lv_obj_remove_style_all(p_label);
        lv_obj_add_style(p_label, ui_theme_style(UI_STYLE_LABEL_SMALL_MUTED),
                         LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_label_set_text(p_label, (p_cfg->p_items[i].p_label == NULL) ? ""
                                                                    : p_cfg->p_items[i].p_label);
        lv_obj_remove_style_all(p_value);
        lv_obj_add_style(p_value, ui_theme_style(UI_STYLE_LABEL_BODY),
                         LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_label_set_text(p_value, (p_cfg->p_items[i].p_value == NULL) ? ""
                                                                    : p_cfg->p_items[i].p_value);
        lv_obj_set_flex_grow(p_value, 1);
        lv_label_set_long_mode(p_value, LV_LABEL_LONG_WRAP);
    }
    return ERR_OK;
}

void ui_comp_descriptions_destroy(ui_comp_descriptions_t *p_descriptions)
{
    if (p_descriptions == NULL) {
        return;
    }
    if (p_descriptions->p_root != NULL) {
        lv_obj_del(p_descriptions->p_root);
        p_descriptions->p_root = NULL;
    }
}
