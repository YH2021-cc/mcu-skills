/**
 * @file    ui_comp_infinite_scroll.c
 * @brief   LVGL v8 无限滚动
 */
#include "ui_comp_infinite_scroll.h"
#include "ui_theme.h"

static void ui_comp_infinite_scroll_event_cb(lv_event_t *p_event)
{
    ui_comp_infinite_scroll_t *p_scroll;

    p_scroll = (ui_comp_infinite_scroll_t *)lv_event_get_user_data(p_event);
    if (p_scroll == NULL || p_scroll->p_root == NULL || p_scroll->cb == NULL) {
        return;
    }
    if (lv_obj_get_scroll_bottom(p_scroll->p_root) <= 0) {
        p_scroll->cb(p_scroll, p_scroll->p_ctx);
    }
}

err_t ui_comp_infinite_scroll_init(ui_comp_infinite_scroll_t *p_scroll,
                                    lv_obj_t *p_parent,
                                    const ui_comp_infinite_scroll_cfg_t *p_cfg)
{
    if (p_scroll == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_scroll->p_root = lv_obj_create(p_parent);
    if (p_scroll->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_scroll->cb = p_cfg->cb;
    p_scroll->p_ctx = p_cfg->p_ctx;
    lv_obj_remove_style_all(p_scroll->p_root);
    lv_obj_add_style(p_scroll->p_root, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_scroll->p_root,
                    (p_cfg->width == 0) ? lv_pct(100) : p_cfg->width,
                    (p_cfg->height == 0) ? 160 : p_cfg->height);
    lv_obj_set_flex_flow(p_scroll->p_root, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(p_scroll->p_root, 4, 0);
    if (p_cfg->cb != NULL) {
        lv_obj_add_event_cb(p_scroll->p_root, ui_comp_infinite_scroll_event_cb,
                            LV_EVENT_SCROLL, p_scroll);
    }
    return ERR_OK;
}

void ui_comp_infinite_scroll_destroy(ui_comp_infinite_scroll_t *p_scroll)
{
    if (p_scroll == NULL) {
        return;
    }
    if (p_scroll->p_root != NULL) {
        lv_obj_del(p_scroll->p_root);
        p_scroll->p_root = NULL;
    }
    p_scroll->cb = NULL;
    p_scroll->p_ctx = NULL;
}
