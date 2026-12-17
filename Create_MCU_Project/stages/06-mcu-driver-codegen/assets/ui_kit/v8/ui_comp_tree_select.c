/**
 * @file    ui_comp_tree_select.c
 * @brief   LVGL v8 树形选择
 */
#include "ui_comp_tree_select.h"
#include "ui_theme.h"

static void ui_comp_tree_select_tree_cb(ui_comp_tree_t *p_tree, uint32_t index,
                                        void *p_ctx)
{
    ui_comp_tree_select_t *p_select;

    (void)p_tree;
    p_select = (ui_comp_tree_select_t *)p_ctx;
    if (p_select == NULL) {
        return;
    }
    if (p_select->p_label != NULL) {
        lv_label_set_text_fmt(p_select->p_label, "Selected: %d", (int)index);
    }
    if (p_select->cb != NULL) {
        p_select->cb(p_select, (int32_t)index, p_select->p_ctx);
    }
}

err_t ui_comp_tree_select_init(ui_comp_tree_select_t *p_select, lv_obj_t *p_parent,
                               const ui_comp_tree_select_cfg_t *p_cfg)
{
    ui_comp_tree_cfg_t tree_cfg = {0};

    if (p_select == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_select->p_root = lv_obj_create(p_parent);
    if (p_select->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_select->p_label = NULL;
    p_select->tree.p_root = NULL;
    p_select->cb = p_cfg->cb;
    p_select->p_ctx = p_cfg->p_ctx;
    lv_obj_remove_style_all(p_select->p_root);
    lv_obj_add_style(p_select->p_root, ui_theme_style(UI_STYLE_CARD),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_select->p_root, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_select->p_root, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(p_select->p_root, 6, 0);
    lv_obj_clear_flag(p_select->p_root, LV_OBJ_FLAG_SCROLLABLE);

    p_select->p_label = lv_label_create(p_select->p_root);
    if (p_select->p_label == NULL) {
        ui_comp_tree_select_destroy(p_select);
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_select->p_label);
    lv_obj_add_style(p_select->p_label, ui_theme_style(UI_STYLE_LABEL_SMALL_MUTED),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_select->p_label, "Selected: -1");

    tree_cfg.p_items = p_cfg->p_items;
    tree_cfg.count = p_cfg->count;
    tree_cfg.cb = ui_comp_tree_select_tree_cb;
    tree_cfg.p_ctx = p_select;
    if (ui_comp_tree_init(&p_select->tree, p_select->p_root, &tree_cfg) != ERR_OK) {
        ui_comp_tree_select_destroy(p_select);
        return ERR_NO_MEM;
    }
    return ERR_OK;
}

void ui_comp_tree_select_destroy(ui_comp_tree_select_t *p_select)
{
    if (p_select == NULL) {
        return;
    }
    if (p_select->p_root != NULL) {
        lv_obj_del(p_select->p_root);
        p_select->p_root = NULL;
    }
    p_select->p_label = NULL;
    p_select->tree.p_root = NULL;
    p_select->cb = NULL;
    p_select->p_ctx = NULL;
}
