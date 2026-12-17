/**
 * @file    ui_comp_splitter.c
 * @brief   LVGL v8 分隔面板组件
 */
#include "ui_comp_splitter.h"
#include "ui_theme.h"

static void ui_comp_splitter_apply_ratio(ui_comp_splitter_t *p_splitter)
{
    int32_t ratio;

    if (p_splitter == NULL || p_splitter->p_pane_a == NULL ||
        p_splitter->p_pane_b == NULL) {
        return;
    }
    ratio = p_splitter->ratio;
    if (ratio < 100) {
        ratio = 100;
    }
    if (ratio > 900) {
        ratio = 900;
    }
    p_splitter->ratio = ratio;
    lv_obj_set_flex_grow(p_splitter->p_pane_a, (uint8_t)(ratio / 100));
    lv_obj_set_flex_grow(p_splitter->p_pane_b, (uint8_t)((1000 - ratio) / 100));
}

static void ui_comp_splitter_event_cb(lv_event_t *p_event)
{
    ui_comp_splitter_t *p_splitter;
    lv_indev_t *p_indev;
    lv_point_t point;
    lv_area_t area;
    int32_t span;
    int32_t ratio;

    p_splitter = (ui_comp_splitter_t *)lv_event_get_user_data(p_event);
    if (p_splitter == NULL || p_splitter->p_root == NULL) {
        return;
    }
    p_indev = lv_indev_get_act();
    if (p_indev == NULL) {
        return;
    }
    lv_indev_get_point(p_indev, &point);
    lv_obj_get_coords(p_splitter->p_root, &area);
    if (p_splitter->vertical) {
        span = area.y2 - area.y1 + 1;
        ratio = (span > 0) ? ((point.y - area.y1) * 1000) / span : 500;
    } else {
        span = area.x2 - area.x1 + 1;
        ratio = (span > 0) ? ((point.x - area.x1) * 1000) / span : 500;
    }
    ui_comp_splitter_set_ratio(p_splitter, ratio);
}

err_t ui_comp_splitter_init(ui_comp_splitter_t *p_splitter, lv_obj_t *p_parent,
                            const ui_comp_splitter_cfg_t *p_cfg)
{
    if (p_splitter == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_splitter->p_root = lv_obj_create(p_parent);
    if (p_splitter->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_splitter->vertical = p_cfg->vertical;
    p_splitter->ratio = (p_cfg->ratio == 0) ? 500 : p_cfg->ratio;
    lv_obj_remove_style_all(p_splitter->p_root);
    lv_obj_add_style(p_splitter->p_root, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_splitter->p_root,
                    (p_cfg->width == 0) ? lv_pct(100) : p_cfg->width,
                    (p_cfg->height == 0) ? lv_pct(100) : p_cfg->height);
    lv_obj_set_flex_flow(p_splitter->p_root,
                         p_cfg->vertical ? LV_FLEX_FLOW_COLUMN : LV_FLEX_FLOW_ROW);
    lv_obj_clear_flag(p_splitter->p_root, LV_OBJ_FLAG_SCROLLABLE);

    p_splitter->p_pane_a = lv_obj_create(p_splitter->p_root);
    p_splitter->p_divider = lv_obj_create(p_splitter->p_root);
    p_splitter->p_pane_b = lv_obj_create(p_splitter->p_root);
    if (p_splitter->p_pane_a == NULL || p_splitter->p_divider == NULL ||
        p_splitter->p_pane_b == NULL) {
        ui_comp_splitter_destroy(p_splitter);
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_splitter->p_pane_a);
    lv_obj_remove_style_all(p_splitter->p_pane_b);
    lv_obj_add_style(p_splitter->p_pane_a, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(p_splitter->p_pane_b, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_clear_flag(p_splitter->p_pane_a, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(p_splitter->p_pane_b, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_remove_style_all(p_splitter->p_divider);
    lv_obj_add_style(p_splitter->p_divider, ui_theme_style(UI_STYLE_DIVIDER),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    if (p_cfg->vertical) {
        lv_obj_set_height(p_splitter->p_divider,
                          (p_cfg->divider_size == 0) ? 8 : p_cfg->divider_size);
        lv_obj_set_width(p_splitter->p_divider, lv_pct(100));
    } else {
        lv_obj_set_width(p_splitter->p_divider,
                         (p_cfg->divider_size == 0) ? 8 : p_cfg->divider_size);
        lv_obj_set_height(p_splitter->p_divider, lv_pct(100));
    }
    lv_obj_add_flag(p_splitter->p_divider, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(p_splitter->p_divider, ui_comp_splitter_event_cb,
                        LV_EVENT_PRESSING, p_splitter);
    ui_comp_splitter_apply_ratio(p_splitter);
    return ERR_OK;
}

void ui_comp_splitter_destroy(ui_comp_splitter_t *p_splitter)
{
    if (p_splitter == NULL) {
        return;
    }
    if (p_splitter->p_root != NULL) {
        lv_obj_del(p_splitter->p_root);
        p_splitter->p_root = NULL;
    }
    p_splitter->p_pane_a = NULL;
    p_splitter->p_pane_b = NULL;
    p_splitter->p_divider = NULL;
}

void ui_comp_splitter_set_ratio(ui_comp_splitter_t *p_splitter, int32_t ratio)
{
    if (p_splitter == NULL) {
        return;
    }
    p_splitter->ratio = ratio;
    ui_comp_splitter_apply_ratio(p_splitter);
}
