/**
 * @file    ui_comp_text.c
 * @brief   LVGL v8 文本组件
 */
#include "ui_comp_text.h"
#include "ui_theme.h"

static ui_style_id_t ui_comp_text_style(ui_comp_text_variant_t variant)
{
    switch (variant) {
    case UI_COMP_TEXT_MUTED:
        return UI_STYLE_LABEL_BODY_MUTED;
    case UI_COMP_TEXT_PRIMARY:
        return UI_STYLE_LABEL_SMALL_PRIMARY;
    case UI_COMP_TEXT_WARNING:
        return UI_STYLE_LABEL_SMALL_WARNING;
    case UI_COMP_TEXT_DANGER:
        return UI_STYLE_LABEL_DANGER;
    case UI_COMP_TEXT_DISABLED:
        return UI_STYLE_LABEL_DISABLED;
    default:
        return UI_STYLE_LABEL_BODY;
    }
}

err_t ui_comp_text_init(ui_comp_text_t *p_text, lv_obj_t *p_parent,
                        const ui_comp_text_cfg_t *p_cfg)
{
    if (p_text == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_text->p_root = lv_label_create(p_parent);
    if (p_text->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_text->variant = p_cfg->variant;
    lv_obj_remove_style_all(p_text->p_root);
    lv_obj_add_style(p_text->p_root, ui_theme_style(ui_comp_text_style(p_cfg->variant)),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_text->p_root, (p_cfg->p_text == NULL) ? "" : p_cfg->p_text);
    lv_obj_set_size(p_text->p_root, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    return ERR_OK;
}

void ui_comp_text_destroy(ui_comp_text_t *p_text)
{
    if (p_text == NULL) {
        return;
    }
    if (p_text->p_root != NULL) {
        lv_obj_del(p_text->p_root);
        p_text->p_root = NULL;
    }
}

void ui_comp_text_set_text(ui_comp_text_t *p_text, const char *p_text_value)
{
    if (p_text == NULL || p_text->p_root == NULL) {
        return;
    }
    lv_label_set_text(p_text->p_root, (p_text_value == NULL) ? "" : p_text_value);
}
