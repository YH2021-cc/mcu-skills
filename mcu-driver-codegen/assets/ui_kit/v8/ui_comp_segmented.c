/**
 * @file    ui_comp_segmented.c
 * @brief   LVGL v8 分段选择组件
 */
#include "ui_comp_segmented.h"
#include "ui_theme.h"

static void ui_comp_segmented_apply_state(ui_comp_segmented_t *p_segmented,
                                          uint32_t selected)
{
    uint32_t i;

    for (i = 0U; i < p_segmented->count; i++) {
        if (i == selected) {
            lv_obj_add_state(p_segmented->items[i].p_button, LV_STATE_CHECKED);
            lv_obj_add_state(p_segmented->items[i].p_label, LV_STATE_CHECKED);
        } else {
            lv_obj_clear_state(p_segmented->items[i].p_button, LV_STATE_CHECKED);
            lv_obj_clear_state(p_segmented->items[i].p_label, LV_STATE_CHECKED);
        }
    }
    p_segmented->selected = selected;
}

static void ui_comp_segmented_item_cb(lv_event_t *p_event)
{
    ui_comp_segmented_item_t *p_item;
    ui_comp_segmented_t *p_segmented;

    p_item = (ui_comp_segmented_item_t *)lv_event_get_user_data(p_event);
    if (p_item == NULL || p_item->p_segmented == NULL) {
        return;
    }
    p_segmented = p_item->p_segmented;
    ui_comp_segmented_apply_state(p_segmented, p_item->index);
    if (p_segmented->cb != NULL) {
        p_segmented->cb(p_segmented, p_item->index, p_segmented->p_ctx);
    }
}

err_t ui_comp_segmented_init(ui_comp_segmented_t *p_segmented, lv_obj_t *p_parent,
                             const ui_comp_segmented_cfg_t *p_cfg)
{
    uint32_t i;
    lv_obj_t *p_button;
    lv_obj_t *p_label;

    if (p_segmented == NULL || p_parent == NULL || p_cfg == NULL ||
        p_cfg->pp_labels == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    if (p_cfg->count < 2U || p_cfg->count > UI_COMP_SEGMENTED_MAX_ITEMS ||
        p_cfg->selected >= p_cfg->count) {
        return ERR_INVALID_PARAM;
    }

    p_segmented->p_root = lv_obj_create(p_parent);
    if (p_segmented->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_segmented->count = p_cfg->count;
    p_segmented->selected = p_cfg->selected;
    p_segmented->cb = p_cfg->cb;
    p_segmented->p_ctx = p_cfg->p_ctx;

    lv_obj_remove_style_all(p_segmented->p_root);
    lv_obj_add_style(p_segmented->p_root, ui_theme_style(UI_STYLE_SEGMENTED),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_segmented->p_root, (p_cfg->width == 0) ? 160 : p_cfg->width,
                    (p_cfg->height == 0) ? 40 : p_cfg->height);
    lv_obj_set_flex_flow(p_segmented->p_root, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_column(p_segmented->p_root, 4, 0);
    lv_obj_clear_flag(p_segmented->p_root, LV_OBJ_FLAG_SCROLLABLE);

    for (i = 0U; i < p_cfg->count; i++) {
        p_button = lv_btn_create(p_segmented->p_root);
        if (p_button == NULL) {
            lv_obj_del(p_segmented->p_root);
            p_segmented->p_root = NULL;
            return ERR_NO_MEM;
        }
        lv_obj_remove_style_all(p_button);
        lv_obj_add_style(p_button, ui_theme_style(UI_STYLE_SEGMENTED_ITEM),
                         LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_add_style(p_button, ui_theme_style(UI_STYLE_SEGMENTED_ITEM_CHECKED),
                         LV_PART_MAIN | LV_STATE_CHECKED);
        lv_obj_set_height(p_button, 32);
        lv_obj_set_flex_grow(p_button, 1);
        lv_obj_clear_flag(p_button, LV_OBJ_FLAG_SCROLLABLE);

        p_label = lv_label_create(p_button);
        if (p_label == NULL) {
            lv_obj_del(p_segmented->p_root);
            p_segmented->p_root = NULL;
            return ERR_NO_MEM;
        }
        lv_obj_remove_style_all(p_label);
        lv_obj_add_style(p_label, ui_theme_style(UI_STYLE_LABEL_BODY),
                         LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_add_style(p_label, ui_theme_style(UI_STYLE_LABEL_ON_PRIMARY),
                         LV_PART_MAIN | LV_STATE_CHECKED);
        lv_label_set_text(p_label, (p_cfg->pp_labels[i] == NULL) ? "" : p_cfg->pp_labels[i]);
        lv_obj_center(p_label);

        p_segmented->items[i].p_button = p_button;
        p_segmented->items[i].p_label = p_label;
        p_segmented->items[i].p_segmented = p_segmented;
        p_segmented->items[i].index = i;
        lv_obj_add_event_cb(p_button, ui_comp_segmented_item_cb,
                            LV_EVENT_CLICKED, &p_segmented->items[i]);
    }
    ui_comp_segmented_apply_state(p_segmented, p_cfg->selected);
    return ERR_OK;
}

void ui_comp_segmented_destroy(ui_comp_segmented_t *p_segmented)
{
    if (p_segmented == NULL) {
        return;
    }
    if (p_segmented->p_root != NULL) {
        lv_obj_del(p_segmented->p_root);
        p_segmented->p_root = NULL;
    }
    p_segmented->count = 0U;
    p_segmented->cb = NULL;
    p_segmented->p_ctx = NULL;
}

void ui_comp_segmented_set_selected(ui_comp_segmented_t *p_segmented,
                                    uint32_t selected)
{
    if (p_segmented == NULL || p_segmented->p_root == NULL ||
        selected >= p_segmented->count) {
        return;
    }
    ui_comp_segmented_apply_state(p_segmented, selected);
}

uint32_t ui_comp_segmented_get_selected(const ui_comp_segmented_t *p_segmented)
{
    if (p_segmented == NULL || p_segmented->p_root == NULL) {
        return 0U;
    }
    return p_segmented->selected;
}
