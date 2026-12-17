/**
 * @file    ui_comp_rate.c
 * @brief   LVGL v8 星级评分
 */
#include "ui_comp_rate.h"
#include "ui_theme.h"

static void ui_comp_rate_refresh(ui_comp_rate_t *p_rate)
{
    int32_t i;

    for (i = 0; i < p_rate->max; i++) {
        if (p_rate->p_items[i] != NULL) {
            lv_label_set_text(p_rate->p_items[i],
                              (i < p_rate->value) ? "\xE2\x98\x85" : "\xE2\x98\x86");
        }
    }
}

static void ui_comp_rate_event_cb(lv_event_t *p_event)
{
    ui_comp_rate_t *p_rate;
    lv_obj_t *p_target;
    int32_t i;

    p_rate = (ui_comp_rate_t *)lv_event_get_user_data(p_event);
    p_target = lv_event_get_target(p_event);
    if (p_rate == NULL || p_target == NULL) {
        return;
    }
    for (i = 0; i < p_rate->max; i++) {
        if (p_rate->p_items[i] == p_target) {
            p_rate->value = i + 1;
            break;
        }
    }
    ui_comp_rate_refresh(p_rate);
    if (p_rate->cb != NULL) {
        p_rate->cb(p_rate, p_rate->value, p_rate->p_ctx);
    }
}

err_t ui_comp_rate_init(ui_comp_rate_t *p_rate, lv_obj_t *p_parent,
                        const ui_comp_rate_cfg_t *p_cfg)
{
    int32_t i;

    if (p_rate == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_rate->max = (p_cfg->max == 0) ? 5 : p_cfg->max;
    if (p_rate->max > (int32_t)UI_COMP_RATE_MAX) {
        p_rate->max = (int32_t)UI_COMP_RATE_MAX;
    }
    p_rate->value = p_cfg->value;
    if (p_rate->value < 0) {
        p_rate->value = 0;
    }
    if (p_rate->value > p_rate->max) {
        p_rate->value = p_rate->max;
    }
    p_rate->cb = p_cfg->cb;
    p_rate->p_ctx = p_cfg->p_ctx;
    p_rate->p_root = lv_obj_create(p_parent);
    if (p_rate->p_root == NULL) {
        return ERR_NO_MEM;
    }
    for (i = 0; i < (int32_t)UI_COMP_RATE_MAX; i++) {
        p_rate->p_items[i] = NULL;
    }
    lv_obj_remove_style_all(p_rate->p_root);
    lv_obj_add_style(p_rate->p_root, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_rate->p_root, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_rate->p_root, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_column(p_rate->p_root, 4, 0);
    lv_obj_clear_flag(p_rate->p_root, LV_OBJ_FLAG_SCROLLABLE);

    for (i = 0; i < p_rate->max; i++) {
        p_rate->p_items[i] = lv_label_create(p_rate->p_root);
        if (p_rate->p_items[i] == NULL) {
            ui_comp_rate_destroy(p_rate);
            return ERR_NO_MEM;
        }
        lv_obj_remove_style_all(p_rate->p_items[i]);
        lv_obj_add_style(p_rate->p_items[i], ui_theme_style(UI_STYLE_LABEL_BODY),
                         LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_add_flag(p_rate->p_items[i], LV_OBJ_FLAG_CLICKABLE);
        lv_obj_add_event_cb(p_rate->p_items[i], ui_comp_rate_event_cb,
                            LV_EVENT_CLICKED, p_rate);
        lv_label_set_text(p_rate->p_items[i], "\xE2\x98\x86");
    }
    ui_comp_rate_refresh(p_rate);
    return ERR_OK;
}

void ui_comp_rate_destroy(ui_comp_rate_t *p_rate)
{
    if (p_rate == NULL) {
        return;
    }
    if (p_rate->p_root != NULL) {
        lv_obj_del(p_rate->p_root);
        p_rate->p_root = NULL;
    }
    for (uint32_t i = 0U; i < UI_COMP_RATE_MAX; i++) {
        p_rate->p_items[i] = NULL;
    }
    p_rate->cb = NULL;
    p_rate->p_ctx = NULL;
}

void ui_comp_rate_set_value(ui_comp_rate_t *p_rate, int32_t value)
{
    if (p_rate == NULL) {
        return;
    }
    if (value < 0) {
        value = 0;
    }
    if (value > p_rate->max) {
        value = p_rate->max;
    }
    p_rate->value = value;
    ui_comp_rate_refresh(p_rate);
}

int32_t ui_comp_rate_get_value(const ui_comp_rate_t *p_rate)
{
    if (p_rate == NULL) {
        return 0;
    }
    return p_rate->value;
}
