/**
 * @file    ui_comp_keyboard.h
 * @brief   LVGL v9 屏幕键盘组件（lv_keyboard）
 */
#ifndef UI_COMP_KEYBOARD_H
#define UI_COMP_KEYBOARD_H

#include <stdint.h>
#include "lvgl.h"
#include "err.h"
#include "ui_comp_textarea.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_keyboard_s ui_comp_keyboard_t;
typedef enum {
    UI_COMP_KEYBOARD_ACTION_READY = 0,
    UI_COMP_KEYBOARD_ACTION_CANCEL
} ui_comp_keyboard_action_t;
typedef void (*ui_comp_keyboard_cb_t)(ui_comp_keyboard_t *p_keyboard,
                                      ui_comp_keyboard_action_t action,
                                      void *p_ctx);

typedef struct {
    int32_t width;          /* 0 -> 296 */
    int32_t height;         /* 0 -> 120 */
    lv_keyboard_mode_t mode;
    ui_comp_textarea_t *p_textarea;
    ui_comp_keyboard_cb_t cb;
    void *p_ctx;
} ui_comp_keyboard_cfg_t;

struct ui_comp_keyboard_s {
    lv_obj_t *p_root;
    ui_comp_keyboard_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_keyboard_init(ui_comp_keyboard_t *p_keyboard, lv_obj_t *p_parent,
                            const ui_comp_keyboard_cfg_t *p_cfg);
void ui_comp_keyboard_destroy(ui_comp_keyboard_t *p_keyboard);
void ui_comp_keyboard_set_textarea(ui_comp_keyboard_t *p_keyboard,
                                   ui_comp_textarea_t *p_textarea);
void ui_comp_keyboard_set_mode(ui_comp_keyboard_t *p_keyboard,
                               lv_keyboard_mode_t mode);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_KEYBOARD_H */
