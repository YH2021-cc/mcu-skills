/**
 * @file    ui_comp_tour.c
 * @brief   LVGL v8 分步引导
 */
#include "ui_comp_tour.h"
#include "ui_theme.h"

static void ui_comp_tour_prev_cb(ui_comp_button_t *p_button, void *p_ctx)
{
    ui_comp_tour_t *p_tour;

    (void)p_button;
    p_tour = (ui_comp_tour_t *)p_ctx;
    if (p_tour == NULL) {
        return;
    }
    if (p_tour->index > 0U) {
        ui_comp_tour_set_step(p_tour, p_tour->index - 1U);
    }
}

static void ui_comp_tour_next_cb(ui_comp_button_t *p_button, void *p_ctx)
{
    ui_comp_tour_t *p_tour;

    (void)p_button;
    p_tour = (ui_comp_tour_t *)p_ctx;
    if (p_tour == NULL) {
        return;
    }
    if (p_tour->index + 1U < p_tour->count) {
        ui_comp_tour_set_step(p_tour, p_tour->index + 1U);
    } else {
        ui_comp_tour_hide(p_tour);
    }
}

err_t ui_comp_tour_init(ui_comp_tour_t *p_tour, lv_obj_t *p_parent,
                        const ui_comp_tour_cfg_t *p_cfg)
{
    lv_obj_t *p_buttons;
    ui_comp_button_cfg_t button_cfg = {0};

    if (p_tour == NULL || p_parent == NULL || p_cfg == NULL ||
        p_cfg->pp_steps == NULL || p_cfg->count == 0U) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_tour->p_root = lv_obj_create(p_parent);
    if (p_tour->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_tour->p_panel = NULL;
    p_tour->p_label = NULL;
    p_tour->prev.p_root = NULL;
    p_tour->next.p_root = NULL;
    p_tour->pp_steps = p_cfg->pp_steps;
    p_tour->count = p_cfg->count;
    p_tour->index = 0U;
    p_tour->visible = false;
    p_tour->cb = p_cfg->cb;
    p_tour->p_ctx = p_cfg->p_ctx;
    lv_obj_remove_style_all(p_tour->p_root);
    lv_obj_add_style(p_tour->p_root, ui_theme_style(UI_STYLE_OVERLAY),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_tour->p_root, lv_pct(100), lv_pct(100));
    lv_obj_clear_flag(p_tour->p_root, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(p_tour->p_root, LV_OBJ_FLAG_HIDDEN);

    p_tour->p_panel = lv_obj_create(p_tour->p_root);
    if (p_tour->p_panel == NULL) {
        ui_comp_tour_destroy(p_tour);
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_tour->p_panel);
    lv_obj_add_style(p_tour->p_panel, ui_theme_style(UI_STYLE_DIALOG),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_tour->p_panel, 280, LV_SIZE_CONTENT);
    lv_obj_center(p_tour->p_panel);
    lv_obj_set_flex_flow(p_tour->p_panel, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(p_tour->p_panel, 8, 0);
    lv_obj_clear_flag(p_tour->p_panel, LV_OBJ_FLAG_SCROLLABLE);

    p_tour->p_label = lv_label_create(p_tour->p_panel);
    p_buttons = lv_obj_create(p_tour->p_panel);
    if (p_tour->p_label == NULL || p_buttons == NULL) {
        ui_comp_tour_destroy(p_tour);
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_tour->p_label);
    lv_obj_add_style(p_tour->p_label, ui_theme_style(UI_STYLE_LABEL_BODY),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_tour->p_label, p_tour->pp_steps[0] ? p_tour->pp_steps[0] : "");
    lv_label_set_long_mode(p_tour->p_label, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(p_tour->p_label, lv_pct(100));
    lv_obj_remove_style_all(p_buttons);
    lv_obj_add_style(p_buttons, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_buttons, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_buttons, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(p_buttons, LV_FLEX_ALIGN_END, LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(p_buttons, 6, 0);
    lv_obj_clear_flag(p_buttons, LV_OBJ_FLAG_SCROLLABLE);

    button_cfg.p_text = "Prev";
    button_cfg.variant = UI_COMP_BUTTON_SECONDARY;
    button_cfg.width = 72;
    button_cfg.height = 36;
    button_cfg.cb = ui_comp_tour_prev_cb;
    button_cfg.p_ctx = p_tour;
    if (ui_comp_button_init(&p_tour->prev, p_buttons, &button_cfg) != ERR_OK) {
        ui_comp_tour_destroy(p_tour);
        return ERR_NO_MEM;
    }
    button_cfg.p_text = "Next";
    button_cfg.cb = ui_comp_tour_next_cb;
    if (ui_comp_button_init(&p_tour->next, p_buttons, &button_cfg) != ERR_OK) {
        ui_comp_tour_destroy(p_tour);
        return ERR_NO_MEM;
    }
    return ERR_OK;
}

void ui_comp_tour_destroy(ui_comp_tour_t *p_tour)
{
    if (p_tour == NULL) {
        return;
    }
    if (p_tour->p_root != NULL) {
        lv_obj_del(p_tour->p_root);
        p_tour->p_root = NULL;
    }
    p_tour->p_panel = NULL;
    p_tour->p_label = NULL;
    p_tour->prev.p_root = NULL;
    p_tour->next.p_root = NULL;
    p_tour->visible = false;
    p_tour->cb = NULL;
    p_tour->p_ctx = NULL;
}

void ui_comp_tour_show(ui_comp_tour_t *p_tour)
{
    if (p_tour == NULL || p_tour->p_root == NULL) {
        return;
    }
    lv_obj_clear_flag(p_tour->p_root, LV_OBJ_FLAG_HIDDEN);
    p_tour->visible = true;
    lv_obj_move_foreground(p_tour->p_root);
}

void ui_comp_tour_hide(ui_comp_tour_t *p_tour)
{
    if (p_tour == NULL || p_tour->p_root == NULL) {
        return;
    }
    lv_obj_add_flag(p_tour->p_root, LV_OBJ_FLAG_HIDDEN);
    p_tour->visible = false;
}

void ui_comp_tour_set_step(ui_comp_tour_t *p_tour, uint32_t index)
{
    if (p_tour == NULL || index >= p_tour->count) {
        return;
    }
    p_tour->index = index;
    if (p_tour->p_label != NULL) {
        lv_label_set_text(p_tour->p_label,
                          p_tour->pp_steps[index] ? p_tour->pp_steps[index] : "");
    }
    if (p_tour->cb != NULL) {
        p_tour->cb(p_tour, index, p_tour->p_ctx);
    }
}
