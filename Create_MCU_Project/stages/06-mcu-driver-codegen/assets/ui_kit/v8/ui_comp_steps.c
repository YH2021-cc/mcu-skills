/**
 * @file    ui_comp_steps.c
 * @brief   LVGL v8 步骤条
 */
#include "ui_comp_steps.h"
#include "ui_theme.h"

static void ui_comp_steps_style_items(ui_comp_steps_t *p_steps)
{
    uint32_t i;

    for (i = 0U; i < p_steps->count; i++) {
        if (p_steps->p_items[i] == NULL) {
            continue;
        }
        lv_obj_remove_style_all(p_steps->p_items[i]);
        lv_obj_add_style(p_steps->p_items[i],
                         ui_theme_style(i == p_steps->active
                                            ? UI_STYLE_LABEL_SMALL_PRIMARY
                                            : UI_STYLE_LABEL_SMALL_MUTED),
                         LV_PART_MAIN | LV_STATE_DEFAULT);
    }
}

static void ui_comp_steps_event_cb(lv_event_t *p_event)
{
    ui_comp_steps_t *p_steps;
    lv_obj_t *p_target;
    uint32_t i;

    p_steps = (ui_comp_steps_t *)lv_event_get_user_data(p_event);
    p_target = lv_event_get_target(p_event);
    if (p_steps == NULL || p_target == NULL) {
        return;
    }
    for (i = 0U; i < p_steps->count; i++) {
        if (p_steps->p_items[i] == p_target) {
            p_steps->active = i;
            ui_comp_steps_style_items(p_steps);
            if (p_steps->cb != NULL) {
                p_steps->cb(p_steps, i, p_steps->p_ctx);
            }
            break;
        }
    }
}

err_t ui_comp_steps_init(ui_comp_steps_t *p_steps, lv_obj_t *p_parent,
                         const ui_comp_steps_cfg_t *p_cfg)
{
    uint32_t i;

    if (p_steps == NULL || p_parent == NULL || p_cfg == NULL ||
        p_cfg->pp_items == NULL || p_cfg->count == 0U) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    if (p_cfg->count > UI_COMP_STEPS_MAX_ITEMS) {
        return ERR_INVALID_PARAM;
    }
    p_steps->p_root = lv_obj_create(p_parent);
    if (p_steps->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_steps->count = p_cfg->count;
    p_steps->active = p_cfg->active;
    p_steps->cb = p_cfg->cb;
    p_steps->p_ctx = p_cfg->p_ctx;
    for (i = 0U; i < UI_COMP_STEPS_MAX_ITEMS; i++) {
        p_steps->p_items[i] = NULL;
    }
    lv_obj_remove_style_all(p_steps->p_root);
    lv_obj_add_style(p_steps->p_root, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_steps->p_root, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_steps->p_root, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_column(p_steps->p_root, 6, 0);
    lv_obj_clear_flag(p_steps->p_root, LV_OBJ_FLAG_SCROLLABLE);

    for (i = 0U; i < p_cfg->count; i++) {
        p_steps->p_items[i] = lv_label_create(p_steps->p_root);
        if (p_steps->p_items[i] == NULL) {
            ui_comp_steps_destroy(p_steps);
            return ERR_NO_MEM;
        }
        lv_obj_set_flex_grow(p_steps->p_items[i], 1);
        lv_obj_set_style_text_align(p_steps->p_items[i], LV_TEXT_ALIGN_CENTER, 0);
        lv_label_set_text(p_steps->p_items[i],
                          (p_cfg->pp_items[i] == NULL) ? "" : p_cfg->pp_items[i]);
        lv_obj_add_flag(p_steps->p_items[i], LV_OBJ_FLAG_CLICKABLE);
        lv_obj_add_event_cb(p_steps->p_items[i], ui_comp_steps_event_cb,
                            LV_EVENT_CLICKED, p_steps);
    }
    ui_comp_steps_style_items(p_steps);
    return ERR_OK;
}

void ui_comp_steps_destroy(ui_comp_steps_t *p_steps)
{
    if (p_steps == NULL) {
        return;
    }
    if (p_steps->p_root != NULL) {
        lv_obj_del(p_steps->p_root);
        p_steps->p_root = NULL;
    }
    for (uint32_t i = 0U; i < UI_COMP_STEPS_MAX_ITEMS; i++) {
        p_steps->p_items[i] = NULL;
    }
    p_steps->count = 0U;
    p_steps->cb = NULL;
    p_steps->p_ctx = NULL;
}

void ui_comp_steps_set_active(ui_comp_steps_t *p_steps, uint32_t index)
{
    if (p_steps == NULL || index >= p_steps->count) {
        return;
    }
    p_steps->active = index;
    ui_comp_steps_style_items(p_steps);
}
