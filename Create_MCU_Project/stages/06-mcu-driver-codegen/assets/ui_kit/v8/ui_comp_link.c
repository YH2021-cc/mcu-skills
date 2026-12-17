/**
 * @file    ui_comp_link.c
 * @brief   LVGL v8 链接组件
 */
#include "ui_comp_link.h"
#include "ui_theme.h"

static void ui_comp_link_event_cb(lv_event_t *p_event)
{
    ui_comp_link_t *p_link;

    p_link = (ui_comp_link_t *)lv_event_get_user_data(p_event);
    if (p_link != NULL && !p_link->disabled && p_link->cb != NULL) {
        p_link->cb(p_link, p_link->p_ctx);
    }
}

err_t ui_comp_link_init(ui_comp_link_t *p_link, lv_obj_t *p_parent,
                        const ui_comp_link_cfg_t *p_cfg)
{
    if (p_link == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_link->p_root = lv_label_create(p_parent);
    if (p_link->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_link->disabled = p_cfg->disabled;
    p_link->cb = p_cfg->cb;
    p_link->p_ctx = p_cfg->p_ctx;
    lv_obj_remove_style_all(p_link->p_root);
    lv_obj_add_style(p_link->p_root, ui_theme_style(UI_STYLE_LABEL_SMALL_PRIMARY),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_link->p_root, (p_cfg->p_text == NULL) ? "" : p_cfg->p_text);
    lv_obj_set_size(p_link->p_root, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_add_flag(p_link->p_root, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(p_link->p_root, ui_comp_link_event_cb, LV_EVENT_CLICKED, p_link);
    if (p_cfg->disabled) {
        ui_comp_link_set_disabled(p_link, true);
    }
    return ERR_OK;
}

void ui_comp_link_destroy(ui_comp_link_t *p_link)
{
    if (p_link == NULL) {
        return;
    }
    if (p_link->p_root != NULL) {
        lv_obj_del(p_link->p_root);
        p_link->p_root = NULL;
    }
    p_link->cb = NULL;
    p_link->p_ctx = NULL;
}

void ui_comp_link_set_text(ui_comp_link_t *p_link, const char *p_text)
{
    if (p_link == NULL || p_link->p_root == NULL) {
        return;
    }
    lv_label_set_text(p_link->p_root, (p_text == NULL) ? "" : p_text);
}

void ui_comp_link_set_disabled(ui_comp_link_t *p_link, bool disabled)
{
    if (p_link == NULL || p_link->p_root == NULL) {
        return;
    }
    p_link->disabled = disabled;
    lv_obj_remove_style_all(p_link->p_root);
    lv_obj_add_style(p_link->p_root,
                     ui_theme_style(disabled ? UI_STYLE_LABEL_DISABLED
                                             : UI_STYLE_LABEL_SMALL_PRIMARY),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    if (disabled) {
        lv_obj_clear_flag(p_link->p_root, LV_OBJ_FLAG_CLICKABLE);
    } else {
        lv_obj_add_flag(p_link->p_root, LV_OBJ_FLAG_CLICKABLE);
    }
}
