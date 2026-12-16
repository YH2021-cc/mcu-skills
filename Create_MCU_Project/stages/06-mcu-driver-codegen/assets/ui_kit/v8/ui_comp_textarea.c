/**
 * @file    ui_comp_textarea.c
 * @brief   LVGL v8 文本输入组件（lv_textarea）
 */
#include "ui_comp_textarea.h"
#include "ui_theme.h"

static void ui_comp_textarea_event_cb(lv_event_t *p_event)
{
    ui_comp_textarea_t *p_textarea;

    p_textarea = (ui_comp_textarea_t *)lv_event_get_user_data(p_event);
    if (p_textarea != NULL && p_textarea->cb != NULL) {
        p_textarea->cb(p_textarea, p_textarea->p_ctx);
    }
}

err_t ui_comp_textarea_init(ui_comp_textarea_t *p_textarea, lv_obj_t *p_parent,
                            const ui_comp_textarea_cfg_t *p_cfg)
{
    int32_t width;
    int32_t height;

    if (p_textarea == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }

    p_textarea->p_root = lv_textarea_create(p_parent);
    if (p_textarea->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_textarea->p_root);
    lv_obj_add_style(p_textarea->p_root, ui_theme_style(UI_STYLE_TEXTAREA),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(p_textarea->p_root, ui_theme_style(UI_STYLE_TEXTAREA_PLACEHOLDER),
                     LV_PART_TEXTAREA_PLACEHOLDER | LV_STATE_DEFAULT);

    width = (p_cfg->width == 0) ? 160 : p_cfg->width;
    height = (p_cfg->height == 0) ? 44 : p_cfg->height;
    lv_obj_set_size(p_textarea->p_root, width, height);

    lv_textarea_set_one_line(p_textarea->p_root, p_cfg->one_line);
    lv_textarea_set_password_mode(p_textarea->p_root, p_cfg->password);
    if (p_cfg->max_length > 0U) {
        lv_textarea_set_max_length(p_textarea->p_root, p_cfg->max_length);
    }
    lv_textarea_set_placeholder_text(p_textarea->p_root,
                                     (p_cfg->p_placeholder == NULL) ? "" : p_cfg->p_placeholder);
    lv_textarea_set_text(p_textarea->p_root, (p_cfg->p_text == NULL) ? "" : p_cfg->p_text);

    p_textarea->cb = p_cfg->cb;
    p_textarea->p_ctx = p_cfg->p_ctx;
    if (p_cfg->cb != NULL) {
        lv_obj_add_event_cb(p_textarea->p_root, ui_comp_textarea_event_cb,
                            LV_EVENT_VALUE_CHANGED, p_textarea);
    }
    return ERR_OK;
}

void ui_comp_textarea_destroy(ui_comp_textarea_t *p_textarea)
{
    if (p_textarea == NULL) {
        return;
    }
    if (p_textarea->p_root != NULL) {
        lv_obj_del(p_textarea->p_root);
        p_textarea->p_root = NULL;
    }
    p_textarea->cb = NULL;
    p_textarea->p_ctx = NULL;
}

void ui_comp_textarea_set_text(ui_comp_textarea_t *p_textarea, const char *p_text)
{
    if (p_textarea == NULL || p_textarea->p_root == NULL) {
        return;
    }
    lv_textarea_set_text(p_textarea->p_root, (p_text == NULL) ? "" : p_text);
}

const char *ui_comp_textarea_get_text(const ui_comp_textarea_t *p_textarea)
{
    if (p_textarea == NULL || p_textarea->p_root == NULL) {
        return "";
    }
    return lv_textarea_get_text(p_textarea->p_root);
}
