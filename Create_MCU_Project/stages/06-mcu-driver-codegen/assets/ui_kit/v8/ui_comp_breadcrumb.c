/**
 * @file    ui_comp_breadcrumb.c
 * @brief   LVGL v8 面包屑
 */
#include "ui_comp_breadcrumb.h"
#include "ui_theme.h"

static void ui_comp_breadcrumb_event_cb(lv_event_t *p_event)
{
    ui_comp_breadcrumb_t *p_breadcrumb;
    lv_obj_t *p_target;
    uint32_t i;

    p_breadcrumb = (ui_comp_breadcrumb_t *)lv_event_get_user_data(p_event);
    p_target = lv_event_get_target(p_event);
    if (p_breadcrumb == NULL || p_target == NULL) {
        return;
    }
    for (i = 0U; i < p_breadcrumb->count; i++) {
        if (p_breadcrumb->p_items[i] == p_target) {
            if (p_breadcrumb->cb != NULL) {
                p_breadcrumb->cb(p_breadcrumb, i, p_breadcrumb->p_ctx);
            }
            break;
        }
    }
}

static void ui_comp_breadcrumb_style_item(ui_comp_breadcrumb_t *p_breadcrumb,
                                           uint32_t index, bool current)
{
    if (p_breadcrumb == NULL || index >= p_breadcrumb->count ||
        p_breadcrumb->p_items[index] == NULL) {
        return;
    }
    lv_obj_remove_style_all(p_breadcrumb->p_items[index]);
    lv_obj_add_style(p_breadcrumb->p_items[index],
                     ui_theme_style(current ? UI_STYLE_LABEL_BODY
                                            : UI_STYLE_LABEL_BODY_MUTED),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
}

err_t ui_comp_breadcrumb_init(ui_comp_breadcrumb_t *p_breadcrumb, lv_obj_t *p_parent,
                              const ui_comp_breadcrumb_cfg_t *p_cfg)
{
    uint32_t i;

    if (p_breadcrumb == NULL || p_parent == NULL || p_cfg == NULL ||
        p_cfg->pp_items == NULL || p_cfg->count == 0U) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    if (p_cfg->count > UI_COMP_BREADCRUMB_MAX_ITEMS) {
        return ERR_INVALID_PARAM;
    }
    p_breadcrumb->p_root = lv_obj_create(p_parent);
    if (p_breadcrumb->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_breadcrumb->count = p_cfg->count;
    p_breadcrumb->cb = p_cfg->cb;
    p_breadcrumb->p_ctx = p_cfg->p_ctx;
    for (i = 0U; i < UI_COMP_BREADCRUMB_MAX_ITEMS; i++) {
        p_breadcrumb->p_items[i] = NULL;
    }
    lv_obj_remove_style_all(p_breadcrumb->p_root);
    lv_obj_add_style(p_breadcrumb->p_root, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_breadcrumb->p_root, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_breadcrumb->p_root, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_column(p_breadcrumb->p_root, 6, 0);
    lv_obj_clear_flag(p_breadcrumb->p_root, LV_OBJ_FLAG_SCROLLABLE);

    for (i = 0U; i < p_cfg->count; i++) {
        if (i > 0U) {
            lv_obj_t *p_sep = lv_label_create(p_breadcrumb->p_root);
            if (p_sep == NULL) {
                ui_comp_breadcrumb_destroy(p_breadcrumb);
                return ERR_NO_MEM;
            }
            lv_obj_remove_style_all(p_sep);
            lv_obj_add_style(p_sep, ui_theme_style(UI_STYLE_LABEL_SMALL_MUTED),
                             LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(p_sep, "/");
        }
        p_breadcrumb->p_items[i] = lv_label_create(p_breadcrumb->p_root);
        if (p_breadcrumb->p_items[i] == NULL) {
            ui_comp_breadcrumb_destroy(p_breadcrumb);
            return ERR_NO_MEM;
        }
        ui_comp_breadcrumb_style_item(p_breadcrumb, i, i + 1U == p_cfg->count);
        lv_label_set_text(p_breadcrumb->p_items[i],
                          (p_cfg->pp_items[i] == NULL) ? "" : p_cfg->pp_items[i]);
        lv_obj_add_flag(p_breadcrumb->p_items[i], LV_OBJ_FLAG_CLICKABLE);
        lv_obj_add_event_cb(p_breadcrumb->p_items[i], ui_comp_breadcrumb_event_cb,
                            LV_EVENT_CLICKED, p_breadcrumb);
    }
    return ERR_OK;
}

void ui_comp_breadcrumb_destroy(ui_comp_breadcrumb_t *p_breadcrumb)
{
    if (p_breadcrumb == NULL) {
        return;
    }
    if (p_breadcrumb->p_root != NULL) {
        lv_obj_del(p_breadcrumb->p_root);
        p_breadcrumb->p_root = NULL;
    }
    for (uint32_t i = 0U; i < UI_COMP_BREADCRUMB_MAX_ITEMS; i++) {
        p_breadcrumb->p_items[i] = NULL;
    }
    p_breadcrumb->count = 0U;
    p_breadcrumb->cb = NULL;
    p_breadcrumb->p_ctx = NULL;
}

void ui_comp_breadcrumb_set_index(ui_comp_breadcrumb_t *p_breadcrumb, uint32_t index)
{
    uint32_t i;

    if (p_breadcrumb == NULL || index >= p_breadcrumb->count) {
        return;
    }
    for (i = 0U; i < p_breadcrumb->count; i++) {
        ui_comp_breadcrumb_style_item(p_breadcrumb, i, i == index);
    }
}
