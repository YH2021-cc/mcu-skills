/**
 * @file    ui_comp_button.c
 * @brief   LVGL v8 按钮组件
 */
#include "ui_comp_button.h"

static void ui_comp_button_event_cb(lv_event_t *p_event)
{
    ui_comp_button_t *p_button;

    p_button = (ui_comp_button_t *)lv_event_get_user_data(p_event);
    if (p_button != NULL && p_button->cb != NULL) {
        p_button->cb(p_button, p_button->p_ctx);
    }
}

static ui_style_id_t ui_comp_button_base_style(ui_comp_button_variant_t variant)
{
    if (variant == UI_COMP_BUTTON_PRIMARY) {
        return UI_STYLE_BUTTON_PRIMARY;
    }
    if (variant == UI_COMP_BUTTON_DANGER) {
        return UI_STYLE_BUTTON_DANGER;
    }
    return UI_STYLE_BUTTON_SECONDARY;
}

static ui_style_id_t ui_comp_button_pressed_style(ui_comp_button_variant_t variant)
{
    if (variant == UI_COMP_BUTTON_PRIMARY) {
        return UI_STYLE_BUTTON_PRIMARY_PRESSED;
    }
    if (variant == UI_COMP_BUTTON_DANGER) {
        return UI_STYLE_BUTTON_DANGER_PRESSED;
    }
    return UI_STYLE_BUTTON_SECONDARY_PRESSED;
}

static ui_style_id_t ui_comp_button_label_style(ui_comp_button_variant_t variant)
{
    if (variant == UI_COMP_BUTTON_PRIMARY) {
        return UI_STYLE_LABEL_ON_PRIMARY;
    }
    if (variant == UI_COMP_BUTTON_DANGER) {
        return UI_STYLE_LABEL_DANGER;
    }
    return UI_STYLE_LABEL_BODY;
}

err_t ui_comp_button_init(ui_comp_button_t *p_button, lv_obj_t *p_parent,
                          const ui_comp_button_cfg_t *p_cfg)
{
    lv_style_t *p_style;
    int32_t height;
    int32_t width;

    if (p_button == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    if (p_cfg->variant != UI_COMP_BUTTON_PRIMARY &&
        p_cfg->variant != UI_COMP_BUTTON_SECONDARY &&
        p_cfg->variant != UI_COMP_BUTTON_DANGER) {
        return ERR_INVALID_PARAM;
    }

    p_button->p_root = lv_btn_create(p_parent);
    if (p_button->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_button->p_label = lv_label_create(p_button->p_root);
    if (p_button->p_label == NULL) {
        lv_obj_del(p_button->p_root);
        p_button->p_root = NULL;
        return ERR_NO_MEM;
    }

    p_button->variant = p_cfg->variant;
    p_button->cb = p_cfg->cb;
    p_button->p_ctx = p_cfg->p_ctx;

    lv_obj_remove_style_all(p_button->p_root);
    p_style = ui_theme_style(ui_comp_button_base_style(p_cfg->variant));
    lv_obj_add_style(p_button->p_root, p_style, LV_PART_MAIN | LV_STATE_DEFAULT);
    p_style = ui_theme_style(ui_comp_button_pressed_style(p_cfg->variant));
    lv_obj_add_style(p_button->p_root, p_style, LV_PART_MAIN | LV_STATE_PRESSED);
    p_style = ui_theme_style(UI_STYLE_BUTTON_DISABLED);
    lv_obj_add_style(p_button->p_root, p_style, LV_PART_MAIN | LV_STATE_DISABLED);
    p_style = ui_theme_style(UI_STYLE_BUTTON_FOCUS);
    lv_obj_add_style(p_button->p_root, p_style, LV_PART_MAIN | LV_STATE_FOCUSED);

    width = (p_cfg->width == 0) ? LV_SIZE_CONTENT : p_cfg->width;
    height = (p_cfg->height == 0) ? 44 : p_cfg->height;
    lv_obj_set_size(p_button->p_root, width, height);
    lv_obj_clear_flag(p_button->p_root, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_remove_style_all(p_button->p_label);
    p_style = ui_theme_style(ui_comp_button_label_style(p_cfg->variant));
    lv_obj_add_style(p_button->p_label, p_style, LV_PART_MAIN | LV_STATE_DEFAULT);
    p_style = ui_theme_style(UI_STYLE_LABEL_DISABLED);
    lv_obj_add_style(p_button->p_label, p_style, LV_PART_MAIN | LV_STATE_DISABLED);
    lv_obj_set_style_text_align(p_button->p_label, LV_TEXT_ALIGN_CENTER, 0);
    lv_label_set_text(p_button->p_label, (p_cfg->p_text == NULL) ? "" : p_cfg->p_text);
    lv_obj_center(p_button->p_label);

    if (p_cfg->cb != NULL) {
        lv_obj_add_event_cb(p_button->p_root, ui_comp_button_event_cb,
                            LV_EVENT_CLICKED, p_button);
    }
    return ERR_OK;
}

void ui_comp_button_destroy(ui_comp_button_t *p_button)
{
    if (p_button == NULL) {
        return;
    }
    if (p_button->p_root != NULL) {
        lv_obj_del(p_button->p_root);
        p_button->p_root = NULL;
    }
    p_button->p_label = NULL;
    p_button->cb = NULL;
    p_button->p_ctx = NULL;
}

void ui_comp_button_set_text(ui_comp_button_t *p_button, const char *p_text)
{
    if (p_button == NULL || p_button->p_label == NULL) {
        return;
    }
    lv_label_set_text(p_button->p_label, (p_text == NULL) ? "" : p_text);
}

void ui_comp_button_set_enabled(ui_comp_button_t *p_button, bool enabled)
{
    if (p_button == NULL || p_button->p_root == NULL) {
        return;
    }
    if (enabled) {
        lv_obj_clear_state(p_button->p_root, LV_STATE_DISABLED);
        if (p_button->p_label != NULL) {
            lv_obj_clear_state(p_button->p_label, LV_STATE_DISABLED);
        }
    } else {
        lv_obj_add_state(p_button->p_root, LV_STATE_DISABLED);
        if (p_button->p_label != NULL) {
            lv_obj_add_state(p_button->p_label, LV_STATE_DISABLED);
        }
    }
}
