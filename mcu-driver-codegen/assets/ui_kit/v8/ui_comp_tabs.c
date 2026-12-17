/**
 * @file    ui_comp_tabs.c
 * @brief   LVGL v8 标签页
 */
#include "ui_comp_tabs.h"
#include "ui_theme.h"

static void ui_comp_tabs_header_cb(ui_comp_segmented_t *p_segmented, uint32_t index,
                                   void *p_ctx)
{
    ui_comp_tabs_t *p_tabs;

    (void)p_segmented;
    p_tabs = (ui_comp_tabs_t *)p_ctx;
    if (p_tabs == NULL) {
        return;
    }
    p_tabs->selected = index;
    if (p_tabs->cb != NULL) {
        p_tabs->cb(p_tabs, index, p_tabs->p_ctx);
    }
}

err_t ui_comp_tabs_init(ui_comp_tabs_t *p_tabs, lv_obj_t *p_parent,
                        const ui_comp_tabs_cfg_t *p_cfg)
{
    ui_comp_segmented_cfg_t segmented_cfg = {0};

    if (p_tabs == NULL || p_parent == NULL || p_cfg == NULL ||
        p_cfg->pp_labels == NULL || p_cfg->count == 0U) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    if (p_cfg->count > UI_COMP_SEGMENTED_MAX_ITEMS) {
        return ERR_INVALID_PARAM;
    }
    p_tabs->p_root = lv_obj_create(p_parent);
    if (p_tabs->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_tabs->p_body = NULL;
    p_tabs->header.p_root = NULL;
    p_tabs->selected = p_cfg->selected;
    p_tabs->cb = p_cfg->cb;
    p_tabs->p_ctx = p_cfg->p_ctx;
    lv_obj_remove_style_all(p_tabs->p_root);
    lv_obj_add_style(p_tabs->p_root, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_tabs->p_root,
                    (p_cfg->width == 0) ? 296 : p_cfg->width, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_tabs->p_root, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(p_tabs->p_root, 6, 0);
    lv_obj_clear_flag(p_tabs->p_root, LV_OBJ_FLAG_SCROLLABLE);

    segmented_cfg.pp_labels = p_cfg->pp_labels;
    segmented_cfg.count = p_cfg->count;
    segmented_cfg.selected = p_cfg->selected;
    segmented_cfg.width = (p_cfg->width == 0) ? 296 : p_cfg->width;
    segmented_cfg.height = 40;
    segmented_cfg.cb = ui_comp_tabs_header_cb;
    segmented_cfg.p_ctx = p_tabs;
    if (ui_comp_segmented_init(&p_tabs->header, p_tabs->p_root,
                               &segmented_cfg) != ERR_OK) {
        ui_comp_tabs_destroy(p_tabs);
        return ERR_NO_MEM;
    }
    p_tabs->p_body = lv_obj_create(p_tabs->p_root);
    if (p_tabs->p_body == NULL) {
        ui_comp_tabs_destroy(p_tabs);
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_tabs->p_body);
    lv_obj_add_style(p_tabs->p_body, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_width(p_tabs->p_body, lv_pct(100));
    lv_obj_set_flex_grow(p_tabs->p_body, 1);
    lv_obj_clear_flag(p_tabs->p_body, LV_OBJ_FLAG_SCROLLABLE);
    return ERR_OK;
}

void ui_comp_tabs_destroy(ui_comp_tabs_t *p_tabs)
{
    if (p_tabs == NULL) {
        return;
    }
    if (p_tabs->p_root != NULL) {
        lv_obj_del(p_tabs->p_root);
        p_tabs->p_root = NULL;
    }
    p_tabs->p_body = NULL;
    p_tabs->header.p_root = NULL;
    p_tabs->cb = NULL;
    p_tabs->p_ctx = NULL;
}

void ui_comp_tabs_set_selected(ui_comp_tabs_t *p_tabs, uint32_t selected)
{
    if (p_tabs == NULL) {
        return;
    }
    p_tabs->selected = selected;
    ui_comp_segmented_set_selected(&p_tabs->header, selected);
}
