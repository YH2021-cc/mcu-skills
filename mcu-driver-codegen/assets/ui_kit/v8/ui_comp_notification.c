/**
 * @file    ui_comp_notification.c
 * @brief   LVGL v8 通知卡片
 */
#include "ui_comp_notification.h"
#include "ui_theme.h"

err_t ui_comp_notification_init(ui_comp_notification_t *p_notification,
                                lv_obj_t *p_parent,
                                const ui_comp_notification_cfg_t *p_cfg)
{
    if (p_notification == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_notification->p_root = lv_obj_create(p_parent);
    if (p_notification->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_notification->p_title = NULL;
    p_notification->p_text = NULL;
    p_notification->visible = false;
    lv_obj_remove_style_all(p_notification->p_root);
    lv_obj_add_style(p_notification->p_root, ui_theme_style(UI_STYLE_DIALOG),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_notification->p_root,
                    (p_cfg->width == 0) ? 240 : p_cfg->width, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_notification->p_root, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(p_notification->p_root, 4, 0);
    lv_obj_clear_flag(p_notification->p_root, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(p_notification->p_root, LV_OBJ_FLAG_HIDDEN);

    p_notification->p_title = lv_label_create(p_notification->p_root);
    p_notification->p_text = lv_label_create(p_notification->p_root);
    if (p_notification->p_title == NULL || p_notification->p_text == NULL) {
        ui_comp_notification_destroy(p_notification);
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_notification->p_title);
    lv_obj_add_style(p_notification->p_title, ui_theme_style(UI_STYLE_LABEL_BODY),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_notification->p_title,
                      (p_cfg->p_title == NULL) ? "" : p_cfg->p_title);
    lv_obj_remove_style_all(p_notification->p_text);
    lv_obj_add_style(p_notification->p_text, ui_theme_style(UI_STYLE_LABEL_BODY_MUTED),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_notification->p_text,
                      (p_cfg->p_text == NULL) ? "" : p_cfg->p_text);
    lv_label_set_long_mode(p_notification->p_text, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(p_notification->p_text, lv_pct(100));
    return ERR_OK;
}

void ui_comp_notification_destroy(ui_comp_notification_t *p_notification)
{
    if (p_notification == NULL) {
        return;
    }
    if (p_notification->p_root != NULL) {
        lv_obj_del(p_notification->p_root);
        p_notification->p_root = NULL;
    }
    p_notification->p_title = NULL;
    p_notification->p_text = NULL;
    p_notification->visible = false;
}

void ui_comp_notification_show(ui_comp_notification_t *p_notification)
{
    if (p_notification == NULL || p_notification->p_root == NULL) {
        return;
    }
    lv_obj_clear_flag(p_notification->p_root, LV_OBJ_FLAG_HIDDEN);
    p_notification->visible = true;
    lv_obj_move_foreground(p_notification->p_root);
}

void ui_comp_notification_hide(ui_comp_notification_t *p_notification)
{
    if (p_notification == NULL || p_notification->p_root == NULL) {
        return;
    }
    lv_obj_add_flag(p_notification->p_root, LV_OBJ_FLAG_HIDDEN);
    p_notification->visible = false;
}

void ui_comp_notification_set_text(ui_comp_notification_t *p_notification,
                                    const char *p_title, const char *p_text)
{
    if (p_notification == NULL) {
        return;
    }
    if (p_notification->p_title != NULL) {
        lv_label_set_text(p_notification->p_title, (p_title == NULL) ? "" : p_title);
    }
    if (p_notification->p_text != NULL) {
        lv_label_set_text(p_notification->p_text, (p_text == NULL) ? "" : p_text);
    }
}
