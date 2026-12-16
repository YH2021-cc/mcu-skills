/**
 * @file    ui_comp_progress.c
 * @brief   LVGL v8 进度条组件（lv_bar）
 */
#include "ui_comp_progress.h"
#include "ui_theme.h"

err_t ui_comp_progress_init(ui_comp_progress_t *p_progress, lv_obj_t *p_parent,
                            const ui_comp_progress_cfg_t *p_cfg)
{
    int32_t width;
    int32_t height;

    if (p_progress == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    if (p_cfg->min >= p_cfg->max) {
        return ERR_INVALID_PARAM;
    }

    p_progress->p_root = lv_bar_create(p_parent);
    if (p_progress->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_progress->p_root);
    lv_obj_add_style(p_progress->p_root, ui_theme_style(UI_STYLE_PROGRESS_TRACK),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(p_progress->p_root, ui_theme_style(UI_STYLE_PROGRESS_INDICATOR),
                     LV_PART_INDICATOR | LV_STATE_DEFAULT);

    width = (p_cfg->width == 0) ? 160 : p_cfg->width;
    height = (p_cfg->height == 0) ? 8 : p_cfg->height;
    lv_obj_set_size(p_progress->p_root, width, height);
    lv_obj_clear_flag(p_progress->p_root, LV_OBJ_FLAG_SCROLLABLE);
    lv_bar_set_range(p_progress->p_root, p_cfg->min, p_cfg->max);
    lv_bar_set_value(p_progress->p_root, p_cfg->value, LV_ANIM_OFF);
    return ERR_OK;
}

void ui_comp_progress_destroy(ui_comp_progress_t *p_progress)
{
    if (p_progress == NULL) {
        return;
    }
    if (p_progress->p_root != NULL) {
        lv_obj_del(p_progress->p_root);
        p_progress->p_root = NULL;
    }
}

void ui_comp_progress_set_value(ui_comp_progress_t *p_progress, int32_t value)
{
    if (p_progress == NULL || p_progress->p_root == NULL) {
        return;
    }
    lv_bar_set_value(p_progress->p_root, value, LV_ANIM_OFF);
}

int32_t ui_comp_progress_get_value(const ui_comp_progress_t *p_progress)
{
    if (p_progress == NULL || p_progress->p_root == NULL) {
        return 0;
    }
    return lv_bar_get_value(p_progress->p_root);
}
