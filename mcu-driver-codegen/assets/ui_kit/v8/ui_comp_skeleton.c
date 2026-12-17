/**
 * @file    ui_comp_skeleton.c
 * @brief   LVGL v8 骨架屏
 */
#include "ui_comp_skeleton.h"
#include "ui_theme.h"

err_t ui_comp_skeleton_init(ui_comp_skeleton_t *p_skeleton, lv_obj_t *p_parent,
                            const ui_comp_skeleton_cfg_t *p_cfg)
{
    int32_t rows;
    int32_t height;
    int32_t i;

    if (p_skeleton == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    rows = (p_cfg->rows == 0) ? 3 : p_cfg->rows;
    height = (p_cfg->height == 0) ? 12 : p_cfg->height;
    p_skeleton->p_root = lv_obj_create(p_parent);
    if (p_skeleton->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_skeleton->p_root);
    lv_obj_add_style(p_skeleton->p_root, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_skeleton->p_root,
                    (p_cfg->width == 0) ? lv_pct(100) : p_cfg->width,
                    LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_skeleton->p_root, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(p_skeleton->p_root, p_cfg->gap, 0);
    lv_obj_clear_flag(p_skeleton->p_root, LV_OBJ_FLAG_SCROLLABLE);

    for (i = 0; i < rows; i++) {
        lv_obj_t *p_row = lv_obj_create(p_skeleton->p_root);
        if (p_row == NULL) {
            ui_comp_skeleton_destroy(p_skeleton);
            return ERR_NO_MEM;
        }
        lv_obj_remove_style_all(p_row);
        lv_obj_add_style(p_row, ui_theme_style(UI_STYLE_SLIDER_TRACK),
                         LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_size(p_row, (i % 2 == 0) ? lv_pct(100) : lv_pct(70), height);
        lv_obj_clear_flag(p_row, LV_OBJ_FLAG_SCROLLABLE);
    }
    return ERR_OK;
}

void ui_comp_skeleton_destroy(ui_comp_skeleton_t *p_skeleton)
{
    if (p_skeleton == NULL) {
        return;
    }
    if (p_skeleton->p_root != NULL) {
        lv_obj_del(p_skeleton->p_root);
        p_skeleton->p_root = NULL;
    }
}
