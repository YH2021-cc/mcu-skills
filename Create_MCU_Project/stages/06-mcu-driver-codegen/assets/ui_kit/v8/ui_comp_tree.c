/**
 * @file    ui_comp_tree.c
 * @brief   LVGL v8 树形控件
 */
#include "ui_comp_tree.h"
#include "ui_theme.h"

static bool ui_comp_tree_has_children(const ui_comp_tree_t *p_tree, uint32_t index)
{
    uint32_t i;

    for (i = index + 1U; i < p_tree->count; i++) {
        if (p_tree->parent[i] == (int32_t)index) {
            return true;
        }
    }
    return false;
}

static bool ui_comp_tree_is_descendant(const ui_comp_tree_t *p_tree,
                                       uint32_t index, uint32_t ancestor)
{
    int32_t parent;
    uint32_t guard = 0U;

    parent = p_tree->parent[index];
    while (parent >= 0 && guard < UI_COMP_TREE_MAX_ITEMS) {
        if ((uint32_t)parent == ancestor) {
            return true;
        }
        parent = p_tree->parent[parent];
        guard++;
    }
    return false;
}

static void ui_comp_tree_refresh_rows(ui_comp_tree_t *p_tree)
{
    uint32_t i;
    uint32_t j;

    for (i = 0U; i < p_tree->count; i++) {
        bool visible = true;
        if (p_tree->p_rows[i] == NULL) {
            continue;
        }
        for (j = 0U; j < i; j++) {
            if (ui_comp_tree_is_descendant(p_tree, i, j) && !p_tree->expanded[j]) {
                visible = false;
                break;
            }
        }
        if (visible) {
            lv_obj_clear_flag(p_tree->p_rows[i], LV_OBJ_FLAG_HIDDEN);
        } else {
            lv_obj_add_flag(p_tree->p_rows[i], LV_OBJ_FLAG_HIDDEN);
        }
        if (p_tree->p_toggles[i] != NULL) {
            lv_label_set_text(p_tree->p_toggles[i],
                              p_tree->expanded[i] ? "v" : ">");
        }
    }
}

static void ui_comp_tree_item_event_cb(lv_event_t *p_event)
{
    ui_comp_tree_t *p_tree;
    lv_obj_t *p_target;
    uint32_t i;

    p_tree = (ui_comp_tree_t *)lv_event_get_user_data(p_event);
    p_target = lv_event_get_target(p_event);
    if (p_tree == NULL || p_target == NULL) {
        return;
    }
    for (i = 0U; i < p_tree->count; i++) {
        if (p_tree->p_labels[i] == p_target) {
            p_tree->selected = (int32_t)i;
            if (p_tree->cb != NULL) {
                p_tree->cb(p_tree, i, p_tree->p_ctx);
            }
            break;
        }
    }
}

static void ui_comp_tree_toggle_event_cb(lv_event_t *p_event)
{
    ui_comp_tree_t *p_tree;
    lv_obj_t *p_target;
    uint32_t i;

    p_tree = (ui_comp_tree_t *)lv_event_get_user_data(p_event);
    p_target = lv_event_get_target(p_event);
    if (p_tree == NULL || p_target == NULL) {
        return;
    }
    for (i = 0U; i < p_tree->count; i++) {
        if (p_tree->p_toggles[i] == p_target) {
            ui_comp_tree_set_expanded(p_tree, i, !p_tree->expanded[i]);
            break;
        }
    }
}

err_t ui_comp_tree_init(ui_comp_tree_t *p_tree, lv_obj_t *p_parent,
                        const ui_comp_tree_cfg_t *p_cfg)
{
    uint32_t i;

    if (p_tree == NULL || p_parent == NULL || p_cfg == NULL ||
        p_cfg->p_items == NULL || p_cfg->count == 0U) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    if (p_cfg->count > UI_COMP_TREE_MAX_ITEMS) {
        return ERR_INVALID_PARAM;
    }
    p_tree->p_root = lv_obj_create(p_parent);
    if (p_tree->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_tree->count = p_cfg->count;
    p_tree->selected = -1;
    p_tree->cb = p_cfg->cb;
    p_tree->p_ctx = p_cfg->p_ctx;
    for (i = 0U; i < UI_COMP_TREE_MAX_ITEMS; i++) {
        p_tree->p_rows[i] = NULL;
        p_tree->p_toggles[i] = NULL;
        p_tree->p_labels[i] = NULL;
        p_tree->parent[i] = -1;
        p_tree->expanded[i] = true;
    }
    for (i = 0U; i < p_cfg->count; i++) {
        int32_t parent = p_cfg->p_items[i].parent;
        if (parent < 0 || (uint32_t)parent >= i) {
            parent = -1;
        }
        p_tree->parent[i] = parent;
    }
    lv_obj_remove_style_all(p_tree->p_root);
    lv_obj_add_style(p_tree->p_root, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_tree->p_root, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_tree->p_root, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(p_tree->p_root, 2, 0);
    lv_obj_clear_flag(p_tree->p_root, LV_OBJ_FLAG_SCROLLABLE);

    for (i = 0U; i < p_cfg->count; i++) {
        uint32_t depth = 0U;
        uint32_t j;
        int32_t parent = p_cfg->p_items[i].parent;
        if (parent < 0 || (uint32_t)parent >= i) {
            parent = -1;
        }
        p_tree->parent[i] = parent;
        for (j = 0U; j < UI_COMP_TREE_MAX_ITEMS; j++) {
            if (parent < 0) {
                break;
            }
            depth++;
            parent = p_tree->parent[parent];
        }
        p_tree->p_rows[i] = lv_obj_create(p_tree->p_root);
        if (p_tree->p_rows[i] == NULL) {
            ui_comp_tree_destroy(p_tree);
            return ERR_NO_MEM;
        }
        lv_obj_remove_style_all(p_tree->p_rows[i]);
        lv_obj_add_style(p_tree->p_rows[i], ui_theme_style(UI_STYLE_PLAIN),
                         LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_size(p_tree->p_rows[i], lv_pct(100), LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(p_tree->p_rows[i], LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(p_tree->p_rows[i], 4, 0);
        lv_obj_set_style_pad_left(p_tree->p_rows[i], (int32_t)(depth * 10U), 0);
        lv_obj_clear_flag(p_tree->p_rows[i], LV_OBJ_FLAG_SCROLLABLE);

        p_tree->p_labels[i] = lv_label_create(p_tree->p_rows[i]);
        if (p_tree->p_labels[i] == NULL) {
            ui_comp_tree_destroy(p_tree);
            return ERR_NO_MEM;
        }
        lv_obj_remove_style_all(p_tree->p_labels[i]);
        lv_obj_add_style(p_tree->p_labels[i], ui_theme_style(UI_STYLE_LABEL_BODY),
                         LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_label_set_text(p_tree->p_labels[i],
                          (p_cfg->p_items[i].p_text == NULL) ? ""
                                                             : p_cfg->p_items[i].p_text);
        lv_obj_add_flag(p_tree->p_labels[i], LV_OBJ_FLAG_CLICKABLE);
        lv_obj_add_event_cb(p_tree->p_labels[i], ui_comp_tree_item_event_cb,
                            LV_EVENT_CLICKED, p_tree);

        if (ui_comp_tree_has_children(p_tree, i)) {
            p_tree->p_toggles[i] = lv_label_create(p_tree->p_rows[i]);
            if (p_tree->p_toggles[i] == NULL) {
                ui_comp_tree_destroy(p_tree);
                return ERR_NO_MEM;
            }
            lv_obj_remove_style_all(p_tree->p_toggles[i]);
            lv_obj_add_style(p_tree->p_toggles[i], ui_theme_style(UI_STYLE_LABEL_SMALL_MUTED),
                             LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(p_tree->p_toggles[i], "v");
            lv_obj_add_flag(p_tree->p_toggles[i], LV_OBJ_FLAG_CLICKABLE);
            lv_obj_add_event_cb(p_tree->p_toggles[i], ui_comp_tree_toggle_event_cb,
                                LV_EVENT_CLICKED, p_tree);
        }
    }
    return ERR_OK;
}

void ui_comp_tree_destroy(ui_comp_tree_t *p_tree)
{
    if (p_tree == NULL) {
        return;
    }
    if (p_tree->p_root != NULL) {
        lv_obj_del(p_tree->p_root);
        p_tree->p_root = NULL;
    }
    for (uint32_t i = 0U; i < UI_COMP_TREE_MAX_ITEMS; i++) {
        p_tree->p_rows[i] = NULL;
        p_tree->p_toggles[i] = NULL;
        p_tree->p_labels[i] = NULL;
        p_tree->parent[i] = -1;
        p_tree->expanded[i] = true;
    }
    p_tree->count = 0U;
    p_tree->selected = -1;
    p_tree->cb = NULL;
    p_tree->p_ctx = NULL;
}

void ui_comp_tree_set_expanded(ui_comp_tree_t *p_tree, uint32_t index, bool expanded)
{
    if (p_tree == NULL || index >= p_tree->count) {
        return;
    }
    p_tree->expanded[index] = expanded;
    ui_comp_tree_refresh_rows(p_tree);
}

int32_t ui_comp_tree_get_selected(const ui_comp_tree_t *p_tree)
{
    if (p_tree == NULL) {
        return -1;
    }
    return p_tree->selected;
}
