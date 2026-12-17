/**
 * @file    ui_comp_tree.h
 * @brief   LVGL v8 树形控件
 */
#ifndef UI_COMP_TREE_H
#define UI_COMP_TREE_H

#include <stdbool.h>
#include <stdint.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

#define UI_COMP_TREE_MAX_ITEMS 16U

typedef struct {
    const char *p_text;
    int32_t parent;     /* -1 -> 根节点 */
} ui_comp_tree_item_t;

typedef struct ui_comp_tree_s ui_comp_tree_t;
typedef void (*ui_comp_tree_cb_t)(ui_comp_tree_t *p_tree, uint32_t index,
                                    void *p_ctx);

typedef struct {
    const ui_comp_tree_item_t *p_items;
    uint32_t count;
    ui_comp_tree_cb_t cb;
    void *p_ctx;
} ui_comp_tree_cfg_t;

struct ui_comp_tree_s {
    lv_obj_t *p_root;
    lv_obj_t *p_rows[UI_COMP_TREE_MAX_ITEMS];
    lv_obj_t *p_toggles[UI_COMP_TREE_MAX_ITEMS];
    lv_obj_t *p_labels[UI_COMP_TREE_MAX_ITEMS];
    int32_t parent[UI_COMP_TREE_MAX_ITEMS];
    bool expanded[UI_COMP_TREE_MAX_ITEMS];
    uint32_t count;
    int32_t selected;
    ui_comp_tree_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_tree_init(ui_comp_tree_t *p_tree, lv_obj_t *p_parent,
                        const ui_comp_tree_cfg_t *p_cfg);
void ui_comp_tree_destroy(ui_comp_tree_t *p_tree);
void ui_comp_tree_set_expanded(ui_comp_tree_t *p_tree, uint32_t index, bool expanded);
int32_t ui_comp_tree_get_selected(const ui_comp_tree_t *p_tree);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_TREE_H */
