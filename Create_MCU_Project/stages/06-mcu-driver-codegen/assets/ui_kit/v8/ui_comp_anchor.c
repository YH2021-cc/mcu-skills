/**
 * @file    ui_comp_anchor.c
 * @brief   LVGL v8 锚点
 */
#include "ui_comp_anchor.h"
#include "ui_theme.h"

static void ui_comp_anchor_style(ui_comp_anchor_t *p_anchor, uint32_t index,
                                  bool active)
{
    if (p_anchor == NULL || index >= p_anchor->count ||
        p_anchor->p_items[index] == NULL) {
        return;
    }
    lv_obj_remove_style_all(p_anchor->p_items[index]);
    lv_obj_add_style(p_anchor->p_items[index],
                     ui_theme_style(active ? UI_STYLE_LABEL_SMALL_PRIMARY
                                           : UI_STYLE_LABEL_BODY_MUTED),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
}

static void ui_comp_anchor_event_cb(lv_event_t *p_event)
{
    ui_comp_anchor_t *p_anchor;
    lv_obj_t *p_target;
    uint32_t i;

    p_anchor = (ui_comp_anchor_t *)lv_event_get_user_data(p_event);
    p_target = lv_event_get_target(p_event);
    if (p_anchor == NULL || p_target == NULL) {
        return;
    }
    for (i = 0U; i < p_anchor->count; i++) {
        if (p_anchor->p_items[i] == p_target) {
            ui_comp_anchor_set_index(p_anchor, i);
            if (p_anchor->cb != NULL) {
                p_anchor->cb(p_anchor, i, p_anchor->p_ctx);
            }
            break;
        }
    }
}

err_t ui_comp_anchor_init(ui_comp_anchor_t *p_anchor, lv_obj_t *p_parent,
                          const ui_comp_anchor_cfg_t *p_cfg)
{
    uint32_t i;

    if (p_anchor == NULL || p_parent == NULL || p_cfg == NULL ||
        p_cfg->pp_items == NULL || p_cfg->count == 0U) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    if (p_cfg->count > UI_COMP_ANCHOR_MAX_ITEMS) {
        return ERR_INVALID_PARAM;
    }
    p_anchor->p_root = lv_obj_create(p_parent);
    if (p_anchor->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_anchor->count = p_cfg->count;
    p_anchor->cb = p_cfg->cb;
    p_anchor->p_ctx = p_cfg->p_ctx;
    for (i = 0U; i < UI_COMP_ANCHOR_MAX_ITEMS; i++) {
        p_anchor->p_items[i] = NULL;
    }
    lv_obj_remove_style_all(p_anchor->p_root);
    lv_obj_add_style(p_anchor->p_root, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_anchor->p_root, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_anchor->p_root, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(p_anchor->p_root, 4, 0);
    lv_obj_clear_flag(p_anchor->p_root, LV_OBJ_FLAG_SCROLLABLE);

    for (i = 0U; i < p_cfg->count; i++) {
        p_anchor->p_items[i] = lv_label_create(p_anchor->p_root);
        if (p_anchor->p_items[i] == NULL) {
            ui_comp_anchor_destroy(p_anchor);
            return ERR_NO_MEM;
        }
        lv_label_set_text(p_anchor->p_items[i],
                          (p_cfg->pp_items[i] == NULL) ? "" : p_cfg->pp_items[i]);
        lv_obj_add_flag(p_anchor->p_items[i], LV_OBJ_FLAG_CLICKABLE);
        lv_obj_add_event_cb(p_anchor->p_items[i], ui_comp_anchor_event_cb,
                            LV_EVENT_CLICKED, p_anchor);
        ui_comp_anchor_style(p_anchor, i, false);
    }
    return ERR_OK;
}

void ui_comp_anchor_destroy(ui_comp_anchor_t *p_anchor)
{
    if (p_anchor == NULL) {
        return;
    }
    if (p_anchor->p_root != NULL) {
        lv_obj_del(p_anchor->p_root);
        p_anchor->p_root = NULL;
    }
    for (uint32_t i = 0U; i < UI_COMP_ANCHOR_MAX_ITEMS; i++) {
        p_anchor->p_items[i] = NULL;
    }
    p_anchor->count = 0U;
    p_anchor->cb = NULL;
    p_anchor->p_ctx = NULL;
}

void ui_comp_anchor_set_index(ui_comp_anchor_t *p_anchor, uint32_t index)
{
    uint32_t i;

    if (p_anchor == NULL || index >= p_anchor->count) {
        return;
    }
    for (i = 0U; i < p_anchor->count; i++) {
        ui_comp_anchor_style(p_anchor, i, i == index);
    }
}
