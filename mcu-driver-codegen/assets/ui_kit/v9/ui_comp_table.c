/**
 * @file    ui_comp_table.c
 * @brief   LVGL v9 表格组件（lv_table）
 */
#include "ui_comp_table.h"
#include "ui_theme.h"

err_t ui_comp_table_init(ui_comp_table_t *p_table, lv_obj_t *p_parent,
                         const ui_comp_table_cfg_t *p_cfg)
{
    if (p_table == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    if (p_cfg->rows == 0U || p_cfg->cols == 0U) {
        return ERR_INVALID_PARAM;
    }

    p_table->p_root = lv_table_create(p_parent);
    if (p_table->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_table->p_root);
    lv_obj_add_style(p_table->p_root, ui_theme_style(UI_STYLE_TABLE),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(p_table->p_root, ui_theme_style(UI_STYLE_TABLE_CELL),
                     LV_PART_ITEMS | LV_STATE_DEFAULT);
    lv_obj_set_size(p_table->p_root, (p_cfg->width == 0) ? 160 : p_cfg->width,
                    (p_cfg->height == 0) ? 100 : p_cfg->height);
    lv_table_set_row_count(p_table->p_root, p_cfg->rows);
    lv_table_set_column_count(p_table->p_root, p_cfg->cols);
    return ERR_OK;
}

void ui_comp_table_destroy(ui_comp_table_t *p_table)
{
    if (p_table == NULL) {
        return;
    }
    if (p_table->p_root != NULL) {
        lv_obj_del(p_table->p_root);
        p_table->p_root = NULL;
    }
}

void ui_comp_table_set_cell(ui_comp_table_t *p_table, uint16_t row, uint16_t col,
                            const char *p_text)
{
    if (p_table == NULL || p_table->p_root == NULL) {
        return;
    }
    lv_table_set_cell_value(p_table->p_root, row, col,
                            (p_text == NULL) ? "" : p_text);
}

void ui_comp_table_set_col_width(ui_comp_table_t *p_table, uint16_t col,
                                 int32_t width)
{
    if (p_table == NULL || p_table->p_root == NULL) {
        return;
    }
    lv_table_set_column_width(p_table->p_root, col, width);
}
