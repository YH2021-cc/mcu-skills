/**
 * @file    ui_comp_pagination.c
 * @brief   LVGL v8 分页
 */
#include "ui_comp_pagination.h"
#include "ui_theme.h"

static void ui_comp_pagination_update(ui_comp_pagination_t *p_pagination)
{
    if (p_pagination == NULL || p_pagination->p_label == NULL) {
        return;
    }
    lv_label_set_text_fmt(p_pagination->p_label, "%u / %u",
                          (unsigned)p_pagination->current,
                          (unsigned)p_pagination->total_pages);
    ui_comp_button_set_enabled(&p_pagination->prev, p_pagination->current > 1U);
    ui_comp_button_set_enabled(&p_pagination->next,
                               p_pagination->current < p_pagination->total_pages);
}

static void ui_comp_pagination_prev_cb(ui_comp_button_t *p_button, void *p_ctx)
{
    ui_comp_pagination_t *p_pagination;

    (void)p_button;
    p_pagination = (ui_comp_pagination_t *)p_ctx;
    if (p_pagination != NULL && p_pagination->current > 1U) {
        p_pagination->current--;
        ui_comp_pagination_update(p_pagination);
        if (p_pagination->cb != NULL) {
            p_pagination->cb(p_pagination, p_pagination->current,
                             p_pagination->p_ctx);
        }
    }
}

static void ui_comp_pagination_next_cb(ui_comp_button_t *p_button, void *p_ctx)
{
    ui_comp_pagination_t *p_pagination;

    (void)p_button;
    p_pagination = (ui_comp_pagination_t *)p_ctx;
    if (p_pagination != NULL && p_pagination->current < p_pagination->total_pages) {
        p_pagination->current++;
        ui_comp_pagination_update(p_pagination);
        if (p_pagination->cb != NULL) {
            p_pagination->cb(p_pagination, p_pagination->current,
                             p_pagination->p_ctx);
        }
    }
}

err_t ui_comp_pagination_init(ui_comp_pagination_t *p_pagination, lv_obj_t *p_parent,
                              const ui_comp_pagination_cfg_t *p_cfg)
{
    ui_comp_button_cfg_t button_cfg;

    if (p_pagination == NULL || p_parent == NULL || p_cfg == NULL ||
        p_cfg->total_pages == 0U) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_pagination->total_pages = p_cfg->total_pages;
    p_pagination->current = (p_cfg->current == 0U) ? 1U : p_cfg->current;
    if (p_pagination->current > p_pagination->total_pages) {
        p_pagination->current = p_pagination->total_pages;
    }
    p_pagination->cb = p_cfg->cb;
    p_pagination->p_ctx = p_cfg->p_ctx;
    p_pagination->p_root = lv_obj_create(p_parent);
    if (p_pagination->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_pagination->p_root);
    lv_obj_add_style(p_pagination->p_root, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_pagination->p_root, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_pagination->p_root, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(p_pagination->p_root, LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(p_pagination->p_root, 8, 0);
    lv_obj_clear_flag(p_pagination->p_root, LV_OBJ_FLAG_SCROLLABLE);

    p_pagination->prev.p_root = NULL;
    p_pagination->next.p_root = NULL;
    button_cfg.p_text = "<";
    button_cfg.variant = UI_COMP_BUTTON_SECONDARY;
    button_cfg.width = 36;
    button_cfg.height = 36;
    button_cfg.cb = ui_comp_pagination_prev_cb;
    button_cfg.p_ctx = p_pagination;
    if (ui_comp_button_init(&p_pagination->prev, p_pagination->p_root,
                            &button_cfg) != ERR_OK) {
        ui_comp_pagination_destroy(p_pagination);
        return ERR_NO_MEM;
    }
    p_pagination->p_label = lv_label_create(p_pagination->p_root);
    if (p_pagination->p_label == NULL) {
        ui_comp_pagination_destroy(p_pagination);
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_pagination->p_label);
    lv_obj_add_style(p_pagination->p_label, ui_theme_style(UI_STYLE_LABEL_BODY),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    button_cfg.p_text = ">";
    button_cfg.cb = ui_comp_pagination_next_cb;
    if (ui_comp_button_init(&p_pagination->next, p_pagination->p_root,
                            &button_cfg) != ERR_OK) {
        ui_comp_pagination_destroy(p_pagination);
        return ERR_NO_MEM;
    }
    ui_comp_pagination_update(p_pagination);
    return ERR_OK;
}

void ui_comp_pagination_destroy(ui_comp_pagination_t *p_pagination)
{
    if (p_pagination == NULL) {
        return;
    }
    if (p_pagination->p_root != NULL) {
        lv_obj_del(p_pagination->p_root);
        p_pagination->p_root = NULL;
    }
    p_pagination->prev.p_root = NULL;
    p_pagination->next.p_root = NULL;
    p_pagination->prev.p_label = NULL;
    p_pagination->next.p_label = NULL;
    p_pagination->p_label = NULL;
    p_pagination->cb = NULL;
    p_pagination->p_ctx = NULL;
}

void ui_comp_pagination_set_current(ui_comp_pagination_t *p_pagination,
                                    uint32_t current)
{
    if (p_pagination == NULL || p_pagination->total_pages == 0U) {
        return;
    }
    if (current < 1U) {
        current = 1U;
    }
    if (current > p_pagination->total_pages) {
        current = p_pagination->total_pages;
    }
    p_pagination->current = current;
    ui_comp_pagination_update(p_pagination);
}

uint32_t ui_comp_pagination_get_current(const ui_comp_pagination_t *p_pagination)
{
    if (p_pagination == NULL) {
        return 0U;
    }
    return p_pagination->current;
}
