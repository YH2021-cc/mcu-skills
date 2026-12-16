/**
 * @file    ui_comp_stepper.c
 * @brief   LVGL v8 数值步进组件
 */
#include "ui_comp_stepper.h"
#include "ui_theme.h"

static void ui_comp_stepper_update(ui_comp_stepper_t *p_stepper)
{
    if (p_stepper == NULL || p_stepper->p_label == NULL) {
        return;
    }
    if (p_stepper->value < p_stepper->min) {
        p_stepper->value = p_stepper->min;
    }
    if (p_stepper->value > p_stepper->max) {
        p_stepper->value = p_stepper->max;
    }
    lv_label_set_text_fmt(p_stepper->p_label, "%d", (int)p_stepper->value);
    ui_comp_button_set_enabled(&p_stepper->minus,
                               p_stepper->value > p_stepper->min);
    ui_comp_button_set_enabled(&p_stepper->plus,
                               p_stepper->value < p_stepper->max);
}

static void ui_comp_stepper_plus_cb(ui_comp_button_t *p_button, void *p_ctx)
{
    ui_comp_stepper_t *p_stepper;

    (void)p_button;
    p_stepper = (ui_comp_stepper_t *)p_ctx;
    if (p_stepper == NULL) {
        return;
    }
    p_stepper->value += p_stepper->step;
    ui_comp_stepper_update(p_stepper);
    if (p_stepper->cb != NULL) {
        p_stepper->cb(p_stepper, p_stepper->p_ctx);
    }
}

static void ui_comp_stepper_minus_cb(ui_comp_button_t *p_button, void *p_ctx)
{
    ui_comp_stepper_t *p_stepper;

    (void)p_button;
    p_stepper = (ui_comp_stepper_t *)p_ctx;
    if (p_stepper == NULL) {
        return;
    }
    p_stepper->value -= p_stepper->step;
    ui_comp_stepper_update(p_stepper);
    if (p_stepper->cb != NULL) {
        p_stepper->cb(p_stepper, p_stepper->p_ctx);
    }
}

err_t ui_comp_stepper_init(ui_comp_stepper_t *p_stepper, lv_obj_t *p_parent,
                           const ui_comp_stepper_cfg_t *p_cfg)
{
    ui_comp_button_cfg_t button_cfg;

    if (p_stepper == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    if (p_cfg->min > p_cfg->max) {
        return ERR_INVALID_PARAM;
    }

    p_stepper->min = p_cfg->min;
    p_stepper->max = p_cfg->max;
    p_stepper->value = p_cfg->value;
    p_stepper->step = (p_cfg->step <= 0) ? 1 : p_cfg->step;
    p_stepper->cb = p_cfg->cb;
    p_stepper->p_ctx = p_cfg->p_ctx;
    p_stepper->minus.p_root = NULL;
    p_stepper->plus.p_root = NULL;

    p_stepper->p_root = lv_obj_create(p_parent);
    if (p_stepper->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_stepper->p_root);
    lv_obj_add_style(p_stepper->p_root, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_stepper->p_root, (p_cfg->width == 0) ? 140 : p_cfg->width,
                    (p_cfg->height == 0) ? 44 : p_cfg->height);
    lv_obj_set_flex_flow(p_stepper->p_root, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(p_stepper->p_root, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(p_stepper->p_root, 8, 0);
    lv_obj_clear_flag(p_stepper->p_root, LV_OBJ_FLAG_SCROLLABLE);

    button_cfg.p_text = "-";
    button_cfg.variant = UI_COMP_BUTTON_SECONDARY;
    button_cfg.width = 36;
    button_cfg.height = 36;
    button_cfg.cb = ui_comp_stepper_minus_cb;
    button_cfg.p_ctx = p_stepper;
    if (ui_comp_button_init(&p_stepper->minus, p_stepper->p_root, &button_cfg) != ERR_OK) {
        lv_obj_del(p_stepper->p_root);
        p_stepper->p_root = NULL;
        return ERR_NO_MEM;
    }

    p_stepper->p_label = lv_label_create(p_stepper->p_root);
    if (p_stepper->p_label == NULL) {
        lv_obj_del(p_stepper->p_root);
        p_stepper->p_root = NULL;
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_stepper->p_label);
    lv_obj_add_style(p_stepper->p_label, ui_theme_style(UI_STYLE_LABEL_TITLE),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_width(p_stepper->p_label, 48);
    lv_obj_set_style_text_align(p_stepper->p_label, LV_TEXT_ALIGN_CENTER, 0);

    button_cfg.p_text = "+";
    button_cfg.cb = ui_comp_stepper_plus_cb;
    if (ui_comp_button_init(&p_stepper->plus, p_stepper->p_root, &button_cfg) != ERR_OK) {
        lv_obj_del(p_stepper->p_root);
        p_stepper->p_root = NULL;
        return ERR_NO_MEM;
    }

    ui_comp_stepper_update(p_stepper);
    return ERR_OK;
}

void ui_comp_stepper_destroy(ui_comp_stepper_t *p_stepper)
{
    if (p_stepper == NULL) {
        return;
    }
    if (p_stepper->p_root != NULL) {
        lv_obj_del(p_stepper->p_root);
        p_stepper->p_root = NULL;
    }
    p_stepper->p_label = NULL;
    p_stepper->minus.p_root = NULL;
    p_stepper->plus.p_root = NULL;
    p_stepper->cb = NULL;
    p_stepper->p_ctx = NULL;
}

void ui_comp_stepper_set_value(ui_comp_stepper_t *p_stepper, int32_t value)
{
    if (p_stepper == NULL || p_stepper->p_root == NULL) {
        return;
    }
    p_stepper->value = value;
    ui_comp_stepper_update(p_stepper);
}

int32_t ui_comp_stepper_get_value(const ui_comp_stepper_t *p_stepper)
{
    if (p_stepper == NULL || p_stepper->p_root == NULL) {
        return 0;
    }
    return p_stepper->value;
}
