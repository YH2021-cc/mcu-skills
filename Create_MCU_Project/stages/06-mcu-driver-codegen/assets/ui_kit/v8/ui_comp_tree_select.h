/**
 * @file    ui_comp_tree_select.h
 * @brief   LVGL v8 树形选择
 */
#ifndef UI_COMP_TREE_SELECT_H
#define UI_COMP_TREE_SELECT_H

#include <stdint.h>
#include "lvgl.h"
#include "err.h"
#include "ui_comp_tree.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_tree_select_s ui_comp_tree_select_t;
typedef void (*ui_comp_tree_select_cb_t)(ui_comp_tree_select_t *p_select,
                                           int32_t index, void *p_ctx);

typedef struct {
    const ui_comp_tree_item_t *p_items;
    uint32_t count;
    ui_comp_tree_select_cb_t cb;
    void *p_ctx;
} ui_comp_tree_select_cfg_t;

struct ui_comp_tree_select_s {
    lv_obj_t *p_root;
    lv_obj_t *p_label;
    ui_comp_tree_t tree;
    ui_comp_tree_select_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_tree_select_init(ui_comp_tree_select_t *p_select, lv_obj_t *p_parent,
                               const ui_comp_tree_select_cfg_t *p_cfg);
void ui_comp_tree_select_destroy(ui_comp_tree_select_t *p_select);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_TREE_SELECT_H */
