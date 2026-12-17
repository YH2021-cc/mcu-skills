/**
 * @file    ui_comp_layout.c
 * @brief   LVGL v8 网格/流式布局组件
 */
#include "ui_comp_layout.h"
#include "ui_theme.h"

err_t ui_comp_layout_init(ui_comp_layout_t *p_layout, lv_obj_t *p_parent,
                          const ui_comp_layout_cfg_t *p_cfg)
{
    uint32_t i;

    if (p_layout == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    if (p_cfg->cells == 0U || p_cfg->cells > UI_COMP_LAYOUT_MAX_CELLS) {
        return ERR_INVALID_PARAM;
    }
    p_layout->p_root = lv_obj_create(p_parent);
    if (p_layout->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_layout->cell_count = p_cfg->cells;
    for (i = 0U; i < UI_COMP_LAYOUT_MAX_CELLS; i++) {
        p_layout->p_cells[i] = NULL;
    }
    lv_obj_remove_style_all(p_layout->p_root);
    lv_obj_add_style(p_layout->p_root, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_layout->p_root,
                    (p_cfg->width == 0) ? lv_pct(100) : p_cfg->width,
                    (p_cfg->height == 0) ? lv_pct(100) : p_cfg->height);
    lv_obj_set_flex_flow(p_layout->p_root,
                         p_cfg->vertical ? LV_FLEX_FLOW_COLUMN : LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_column(p_layout->p_root, p_cfg->gap, 0);
    lv_obj_set_style_pad_row(p_layout->p_root, p_cfg->gap, 0);
    lv_obj_clear_flag(p_layout->p_root, LV_OBJ_FLAG_SCROLLABLE);

    for (i = 0U; i < p_cfg->cells; i++) {
        p_layout->p_cells[i] = lv_obj_create(p_layout->p_root);
        if (p_layout->p_cells[i] == NULL) {
            ui_comp_layout_destroy(p_layout);
            return ERR_NO_MEM;
        }
        lv_obj_remove_style_all(p_layout->p_cells[i]);
        lv_obj_add_style(p_layout->p_cells[i], ui_theme_style(UI_STYLE_PLAIN),
                         LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_flex_grow(p_layout->p_cells[i], 1);
        if (p_cfg->vertical) {
            lv_obj_set_width(p_layout->p_cells[i], lv_pct(100));
        } else {
            lv_obj_set_height(p_layout->p_cells[i], lv_pct(100));
        }
        lv_obj_clear_flag(p_layout->p_cells[i], LV_OBJ_FLAG_SCROLLABLE);
    }
    return ERR_OK;
}

void ui_comp_layout_destroy(ui_comp_layout_t *p_layout)
{
    if (p_layout == NULL) {
        return;
    }
    if (p_layout->p_root != NULL) {
        lv_obj_del(p_layout->p_root);
        p_layout->p_root = NULL;
    }
    for (uint32_t i = 0U; i < UI_COMP_LAYOUT_MAX_CELLS; i++) {
        p_layout->p_cells[i] = NULL;
    }
    p_layout->cell_count = 0U;
}

lv_obj_t *ui_comp_layout_get_cell(ui_comp_layout_t *p_layout, uint32_t index)
{
    if (p_layout == NULL || index >= p_layout->cell_count ||
        index >= UI_COMP_LAYOUT_MAX_CELLS) {
        return NULL;
    }
    return p_layout->p_cells[index];
}
