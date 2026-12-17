/**
 * @file    ui_comp_layout.h
 * @brief   LVGL v8 网格/流式布局组件
 */
#ifndef UI_COMP_LAYOUT_H
#define UI_COMP_LAYOUT_H

#include <stdbool.h>
#include <stdint.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

#define UI_COMP_LAYOUT_MAX_CELLS 8U

typedef struct ui_comp_layout_s ui_comp_layout_t;

typedef struct {
    uint32_t cells;         /* 1..8 */
    bool vertical;
    int32_t gap;
    int32_t width;          /* 0 -> 100% */
    int32_t height;         /* 0 -> 100% */
} ui_comp_layout_cfg_t;

struct ui_comp_layout_s {
    lv_obj_t *p_root;
    lv_obj_t *p_cells[UI_COMP_LAYOUT_MAX_CELLS];
    uint32_t cell_count;
};

err_t ui_comp_layout_init(ui_comp_layout_t *p_layout, lv_obj_t *p_parent,
                          const ui_comp_layout_cfg_t *p_cfg);
void ui_comp_layout_destroy(ui_comp_layout_t *p_layout);
lv_obj_t *ui_comp_layout_get_cell(ui_comp_layout_t *p_layout, uint32_t index);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_LAYOUT_H */
