/**
 * @file    ui_comp_carousel.c
 * @brief   LVGL v8 文字走马灯
 */
#include "ui_comp_carousel.h"
#include "ui_theme.h"

static void ui_comp_carousel_prev_cb(ui_comp_button_t *p_button, void *p_ctx)
{
    ui_comp_carousel_t *p_carousel;

    (void)p_button;
    p_carousel = (ui_comp_carousel_t *)p_ctx;
    if (p_carousel == NULL) {
        return;
    }
    ui_comp_carousel_set_index(p_carousel,
                               (p_carousel->index == 0U) ? 0U
                                                         : p_carousel->index - 1U);
    if (p_carousel->cb != NULL) {
        p_carousel->cb(p_carousel, p_carousel->index, p_carousel->p_ctx);
    }
}

static void ui_comp_carousel_next_cb(ui_comp_button_t *p_button, void *p_ctx)
{
    ui_comp_carousel_t *p_carousel;

    (void)p_button;
    p_carousel = (ui_comp_carousel_t *)p_ctx;
    if (p_carousel == NULL) {
        return;
    }
    ui_comp_carousel_set_index(p_carousel,
                               (p_carousel->index + 1U >= p_carousel->count)
                                   ? p_carousel->count - 1U
                                   : p_carousel->index + 1U);
    if (p_carousel->cb != NULL) {
        p_carousel->cb(p_carousel, p_carousel->index, p_carousel->p_ctx);
    }
}

err_t ui_comp_carousel_init(ui_comp_carousel_t *p_carousel, lv_obj_t *p_parent,
                            const ui_comp_carousel_cfg_t *p_cfg)
{
    ui_comp_button_cfg_t button_cfg = {0};

    if (p_carousel == NULL || p_parent == NULL || p_cfg == NULL ||
        p_cfg->pp_items == NULL || p_cfg->count == 0U) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_carousel->p_root = lv_obj_create(p_parent);
    if (p_carousel->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_carousel->p_label = NULL;
    p_carousel->p_buttons = NULL;
    p_carousel->prev.p_root = NULL;
    p_carousel->next.p_root = NULL;
    p_carousel->pp_items = p_cfg->pp_items;
    p_carousel->count = p_cfg->count;
    p_carousel->index = p_cfg->initial;
    if (p_carousel->index >= p_carousel->count) {
        p_carousel->index = 0U;
    }
    p_carousel->cb = p_cfg->cb;
    p_carousel->p_ctx = p_cfg->p_ctx;
    lv_obj_remove_style_all(p_carousel->p_root);
    lv_obj_add_style(p_carousel->p_root, ui_theme_style(UI_STYLE_CARD),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_carousel->p_root,
                    (p_cfg->width == 0) ? 240 : p_cfg->width, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_carousel->p_root, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(p_carousel->p_root, 6, 0);
    lv_obj_clear_flag(p_carousel->p_root, LV_OBJ_FLAG_SCROLLABLE);

    p_carousel->p_label = lv_label_create(p_carousel->p_root);
    p_carousel->p_buttons = lv_obj_create(p_carousel->p_root);
    if (p_carousel->p_label == NULL || p_carousel->p_buttons == NULL) {
        ui_comp_carousel_destroy(p_carousel);
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_carousel->p_label);
    lv_obj_add_style(p_carousel->p_label, ui_theme_style(UI_STYLE_LABEL_BODY),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_width(p_carousel->p_label, lv_pct(100));
    lv_label_set_text(p_carousel->p_label,
                      p_carousel->pp_items[p_carousel->index] ? p_carousel->pp_items[p_carousel->index] : "");
    lv_obj_remove_style_all(p_carousel->p_buttons);
    lv_obj_add_style(p_carousel->p_buttons, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_carousel->p_buttons, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_carousel->p_buttons, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(p_carousel->p_buttons, LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(p_carousel->p_buttons, 6, 0);
    lv_obj_clear_flag(p_carousel->p_buttons, LV_OBJ_FLAG_SCROLLABLE);

    button_cfg.p_text = "<";
    button_cfg.variant = UI_COMP_BUTTON_SECONDARY;
    button_cfg.width = 40;
    button_cfg.height = 34;
    button_cfg.cb = ui_comp_carousel_prev_cb;
    button_cfg.p_ctx = p_carousel;
    if (ui_comp_button_init(&p_carousel->prev, p_carousel->p_buttons,
                            &button_cfg) != ERR_OK) {
        ui_comp_carousel_destroy(p_carousel);
        return ERR_NO_MEM;
    }
    button_cfg.p_text = ">";
    button_cfg.cb = ui_comp_carousel_next_cb;
    if (ui_comp_button_init(&p_carousel->next, p_carousel->p_buttons,
                            &button_cfg) != ERR_OK) {
        ui_comp_carousel_destroy(p_carousel);
        return ERR_NO_MEM;
    }
    return ERR_OK;
}

void ui_comp_carousel_destroy(ui_comp_carousel_t *p_carousel)
{
    if (p_carousel == NULL) {
        return;
    }
    if (p_carousel->p_root != NULL) {
        lv_obj_del(p_carousel->p_root);
        p_carousel->p_root = NULL;
    }
    p_carousel->p_label = NULL;
    p_carousel->p_buttons = NULL;
    p_carousel->prev.p_root = NULL;
    p_carousel->next.p_root = NULL;
    p_carousel->cb = NULL;
    p_carousel->p_ctx = NULL;
}

void ui_comp_carousel_set_index(ui_comp_carousel_t *p_carousel, uint32_t index)
{
    if (p_carousel == NULL || index >= p_carousel->count) {
        return;
    }
    p_carousel->index = index;
    if (p_carousel->p_label != NULL) {
        lv_label_set_text(p_carousel->p_label,
                          p_carousel->pp_items[index] ? p_carousel->pp_items[index] : "");
    }
}
