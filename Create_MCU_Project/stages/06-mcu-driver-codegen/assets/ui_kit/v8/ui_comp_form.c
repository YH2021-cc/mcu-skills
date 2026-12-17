/**
 * @file    ui_comp_form.c
 * @brief   LVGL v8 表单容器
 */
#include "ui_comp_form.h"
#include "ui_theme.h"

err_t ui_comp_form_init(ui_comp_form_t *p_form, lv_obj_t *p_parent,
                        const ui_comp_form_cfg_t *p_cfg)
{
    if (p_form == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_form->p_root = lv_obj_create(p_parent);
    if (p_form->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_form->p_root);
    lv_obj_add_style(p_form->p_root, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_form->p_root,
                    (p_cfg->width == 0) ? lv_pct(100) : p_cfg->width,
                    (p_cfg->height == 0) ? LV_SIZE_CONTENT : p_cfg->height);
    lv_obj_set_flex_flow(p_form->p_root, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(p_form->p_root, p_cfg->gap, 0);
    lv_obj_clear_flag(p_form->p_root, LV_OBJ_FLAG_SCROLLABLE);
    return ERR_OK;
}

void ui_comp_form_destroy(ui_comp_form_t *p_form)
{
    if (p_form == NULL) {
        return;
    }
    if (p_form->p_root != NULL) {
        lv_obj_del(p_form->p_root);
        p_form->p_root = NULL;
    }
}
