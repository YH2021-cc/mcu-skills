/**
 * @file    ui_comp_loading.c
 * @brief   LVGL v8 加载状态组件（spinner + 文案）
 */
#include "ui_comp_loading.h"
#include "ui_theme.h"

err_t ui_comp_loading_init(ui_comp_loading_t *p_loading, lv_obj_t *p_parent,
                           const ui_comp_loading_cfg_t *p_cfg)
{
    ui_comp_spinner_cfg_t spinner_cfg;

    if (p_loading == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }

    p_loading->p_root = lv_obj_create(p_parent);
    if (p_loading->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_loading->p_root);
    lv_obj_add_style(p_loading->p_root, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_loading->p_root, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_loading->p_root, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(p_loading->p_root, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_row(p_loading->p_root, 8, 0);
    lv_obj_clear_flag(p_loading->p_root, LV_OBJ_FLAG_SCROLLABLE);

    spinner_cfg.size = (p_cfg->spinner_size == 0) ? 40 : p_cfg->spinner_size;
    spinner_cfg.time = 1000;
    spinner_cfg.arc_sweep = 60;
    if (ui_comp_spinner_init(&p_loading->spinner, p_loading->p_root, &spinner_cfg) != ERR_OK) {
        lv_obj_del(p_loading->p_root);
        p_loading->p_root = NULL;
        return ERR_GENERAL;
    }

    p_loading->p_label = lv_label_create(p_loading->p_root);
    if (p_loading->p_label == NULL) {
        lv_obj_del(p_loading->p_root);
        p_loading->p_root = NULL;
        p_loading->spinner.p_root = NULL;
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_loading->p_label);
    lv_obj_add_style(p_loading->p_label, ui_theme_style(UI_STYLE_LABEL_SMALL_MUTED),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_loading->p_label, (p_cfg->p_text == NULL) ? "" : p_cfg->p_text);
    return ERR_OK;
}

void ui_comp_loading_destroy(ui_comp_loading_t *p_loading)
{
    if (p_loading == NULL) {
        return;
    }
    if (p_loading->p_root != NULL) {
        lv_obj_del(p_loading->p_root);
        p_loading->p_root = NULL;
    }
    p_loading->spinner.p_root = NULL;
    p_loading->p_label = NULL;
}

void ui_comp_loading_set_text(ui_comp_loading_t *p_loading, const char *p_text)
{
    if (p_loading == NULL || p_loading->p_label == NULL) {
        return;
    }
    lv_label_set_text(p_loading->p_label, (p_text == NULL) ? "" : p_text);
}
