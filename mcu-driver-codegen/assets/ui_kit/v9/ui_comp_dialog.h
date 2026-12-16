/**
 * @file    ui_comp_dialog.h
 * @brief   LVGL v9 弹窗组件
 */
#ifndef UI_COMP_DIALOG_H
#define UI_COMP_DIALOG_H

#include "lvgl.h"
#include "err.h"
#include "ui_comp_button.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    UI_COMP_DIALOG_ACTION_CONFIRM = 0,
    UI_COMP_DIALOG_ACTION_CANCEL
} ui_comp_dialog_action_t;

typedef struct ui_comp_dialog_s ui_comp_dialog_t;
typedef void (*ui_comp_dialog_cb_t)(ui_comp_dialog_t *p_dialog,
                                    ui_comp_dialog_action_t action,
                                    void *p_ctx);

typedef struct {
    const char *p_title;
    const char *p_message;
    const char *p_confirm_text;     /* NULL -> "确认" */
    const char *p_cancel_text;      /* NULL -> "取消" */
    int32_t width;                  /* 0 -> 240 */
    ui_comp_dialog_cb_t cb;
    void *p_ctx;
} ui_comp_dialog_cfg_t;

struct ui_comp_dialog_s {
    lv_obj_t *p_root;
    lv_obj_t *p_card;
    ui_comp_button_t confirm;
    ui_comp_button_t cancel;
    ui_comp_dialog_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_dialog_init(ui_comp_dialog_t *p_dialog, lv_obj_t *p_parent,
                          const ui_comp_dialog_cfg_t *p_cfg);
void ui_comp_dialog_destroy(ui_comp_dialog_t *p_dialog);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_DIALOG_H */
