/**
 * @file    ui_comp_keyboard.c
 * @brief   LVGL v9 屏幕键盘组件（lv_keyboard）
 */
#include "ui_comp_keyboard.h"
#include "ui_theme.h"

static void ui_comp_keyboard_event_cb(lv_event_t *p_event)
{
    ui_comp_keyboard_t *p_keyboard;
    lv_event_code_t code;

    p_keyboard = (ui_comp_keyboard_t *)lv_event_get_user_data(p_event);
    if (p_keyboard == NULL || p_keyboard->cb == NULL) {
        return;
    }

    code = lv_event_get_code(p_event);
    if (code == LV_EVENT_READY) {
        p_keyboard->cb(p_keyboard, UI_COMP_KEYBOARD_ACTION_READY, p_keyboard->p_ctx);
    } else if (code == LV_EVENT_CANCEL) {
        p_keyboard->cb(p_keyboard, UI_COMP_KEYBOARD_ACTION_CANCEL, p_keyboard->p_ctx);
    }
}

err_t ui_comp_keyboard_init(ui_comp_keyboard_t *p_keyboard, lv_obj_t *p_parent,
                            const ui_comp_keyboard_cfg_t *p_cfg)
{
    if (p_keyboard == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }

    p_keyboard->p_root = lv_keyboard_create(p_parent);
    if (p_keyboard->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_keyboard->p_root);
    lv_obj_add_style(p_keyboard->p_root, ui_theme_style(UI_STYLE_KEYBOARD),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(p_keyboard->p_root, ui_theme_style(UI_STYLE_KEYBOARD_BTN),
                     LV_PART_ITEMS | LV_STATE_DEFAULT);
    lv_obj_add_style(p_keyboard->p_root, ui_theme_style(UI_STYLE_KEYBOARD_BTN_PRESSED),
                     LV_PART_ITEMS | LV_STATE_PRESSED);
    lv_obj_set_size(p_keyboard->p_root, (p_cfg->width == 0) ? 296 : p_cfg->width,
                    (p_cfg->height == 0) ? 120 : p_cfg->height);
    lv_keyboard_set_mode(p_keyboard->p_root, p_cfg->mode);
    if (p_cfg->p_textarea != NULL && p_cfg->p_textarea->p_root != NULL) {
        lv_keyboard_set_textarea(p_keyboard->p_root, p_cfg->p_textarea->p_root);
    }

    p_keyboard->cb = p_cfg->cb;
    p_keyboard->p_ctx = p_cfg->p_ctx;
    if (p_cfg->cb != NULL) {
        lv_obj_add_event_cb(p_keyboard->p_root, ui_comp_keyboard_event_cb,
                            LV_EVENT_READY, p_keyboard);
        lv_obj_add_event_cb(p_keyboard->p_root, ui_comp_keyboard_event_cb,
                            LV_EVENT_CANCEL, p_keyboard);
    }
    return ERR_OK;
}

void ui_comp_keyboard_destroy(ui_comp_keyboard_t *p_keyboard)
{
    if (p_keyboard == NULL) {
        return;
    }
    if (p_keyboard->p_root != NULL) {
        lv_obj_del(p_keyboard->p_root);
        p_keyboard->p_root = NULL;
    }
    p_keyboard->cb = NULL;
    p_keyboard->p_ctx = NULL;
}

void ui_comp_keyboard_set_textarea(ui_comp_keyboard_t *p_keyboard,
                                   ui_comp_textarea_t *p_textarea)
{
    if (p_keyboard == NULL || p_keyboard->p_root == NULL) {
        return;
    }
    if (p_textarea == NULL) {
        lv_keyboard_set_textarea(p_keyboard->p_root, NULL);
    } else if (p_textarea->p_root != NULL) {
        lv_keyboard_set_textarea(p_keyboard->p_root, p_textarea->p_root);
    }
}

void ui_comp_keyboard_set_mode(ui_comp_keyboard_t *p_keyboard,
                               lv_keyboard_mode_t mode)
{
    if (p_keyboard == NULL || p_keyboard->p_root == NULL) {
        return;
    }
    lv_keyboard_set_mode(p_keyboard->p_root, mode);
}
