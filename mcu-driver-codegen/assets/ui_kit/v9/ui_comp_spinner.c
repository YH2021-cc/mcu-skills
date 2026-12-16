/**
 * @file    ui_comp_spinner.c
 * @brief   LVGL v9 加载指示组件（lv_spinner）
 */
#include "ui_comp_spinner.h"
#include "ui_theme.h"

err_t ui_comp_spinner_init(ui_comp_spinner_t *p_spinner, lv_obj_t *p_parent,
                           const ui_comp_spinner_cfg_t *p_cfg)
{
    int32_t size;
    uint32_t time;
    uint32_t arc_sweep;

    if (p_spinner == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }

    size = (p_cfg->size == 0) ? 40 : p_cfg->size;
    time = (p_cfg->time == 0) ? 1000 : p_cfg->time;
    arc_sweep = (p_cfg->arc_sweep == 0) ? 60 : p_cfg->arc_sweep;
    p_spinner->p_root = lv_spinner_create(p_parent);
    if (p_spinner->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_spinner->p_root);
    lv_obj_add_style(p_spinner->p_root, ui_theme_style(UI_STYLE_ARC_MAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(p_spinner->p_root, ui_theme_style(UI_STYLE_ARC_INDICATOR),
                     LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_spinner_set_anim_params(p_spinner->p_root, time, arc_sweep);
    lv_obj_set_size(p_spinner->p_root, size, size);
    lv_obj_set_scrollable(p_spinner->p_root, false);
    return ERR_OK;
}

void ui_comp_spinner_destroy(ui_comp_spinner_t *p_spinner)
{
    if (p_spinner == NULL) {
        return;
    }
    if (p_spinner->p_root != NULL) {
        lv_obj_del(p_spinner->p_root);
        p_spinner->p_root = NULL;
    }
}
