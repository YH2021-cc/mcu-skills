/**
 * @file    ui_comp_table.h
 * @brief   LVGL v8 表格组件（lv_table）
 */
#ifndef UI_COMP_TABLE_H
#define UI_COMP_TABLE_H

#include <stdint.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    lv_obj_t *p_root;
} ui_comp_table_t;

typedef struct {
    uint16_t rows;
    uint16_t cols;
    int32_t width;          /* 0 -> 160 */
    int32_t height;         /* 0 -> 100 */
} ui_comp_table_cfg_t;

err_t ui_comp_table_init(ui_comp_table_t *p_table, lv_obj_t *p_parent,
                         const ui_comp_table_cfg_t *p_cfg);
void ui_comp_table_destroy(ui_comp_table_t *p_table);
void ui_comp_table_set_cell(ui_comp_table_t *p_table, uint16_t row, uint16_t col,
                            const char *p_text);
void ui_comp_table_set_col_width(ui_comp_table_t *p_table, uint16_t col,
                                 int32_t width);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_TABLE_H */
