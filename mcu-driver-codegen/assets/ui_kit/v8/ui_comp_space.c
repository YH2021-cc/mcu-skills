/**
 * @file    ui_comp_space.c
 * @brief   LVGL v8 间距容器组件
 */
#include "ui_comp_space.h"
#include "ui_theme.h"

err_t ui_comp_space_init(ui_comp_space_t *p_space, lv_obj_t *p_parent,
                         const ui_comp_space_cfg_t *p_cfg)
{
    if (p_space == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_space->p_root = lv_obj_create(p_parent);
    if (p_space->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_space->p_root);
    lv_obj_add_style(p_space->p_root, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_space->p_root,
                    (p_cfg->width == 0) ? LV_SIZE_CONTENT : p_cfg->width,
                    (p_cfg->height == 0) ? LV_SIZE_CONTENT : p_cfg->height);
    lv_obj_set_flex_flow(p_space->p_root,
                         p_cfg->vertical ? LV_FLEX_FLOW_COLUMN : LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_column(p_space->p_root, p_cfg->gap, 0);
    lv_obj_set_style_pad_row(p_space->p_root, p_cfg->gap, 0);
    lv_obj_clear_flag(p_space->p_root, LV_OBJ_FLAG_SCROLLABLE);
    return ERR_OK;
}

void ui_comp_space_destroy(ui_comp_space_t *p_space)
{
    if (p_space == NULL) {
        return;
    }
    if (p_space->p_root != NULL) {
        lv_obj_del(p_space->p_root);
        p_space->p_root = NULL;
    }
}
