/**
 * @file    ui_comp_error.h
 * @brief   LVGL v9 错误状态组件
 */
#ifndef UI_COMP_ERROR_H
#define UI_COMP_ERROR_H

#include "lvgl.h"
#include "err.h"
#include "ui_comp_button.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_error_s ui_comp_error_t;
typedef void (*ui_comp_error_cb_t)(ui_comp_error_t *p_error, void *p_ctx);

typedef struct {
    const char *p_title;
    const char *p_message;
    const char *p_action_text;  /* NULL -> "Retry" */
    ui_comp_error_cb_t cb;
    void *p_ctx;
} ui_comp_error_cfg_t;

struct ui_comp_error_s {
    lv_obj_t *p_root;
    lv_obj_t *p_title;
    lv_obj_t *p_message;
    ui_comp_button_t action;
    ui_comp_error_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_error_init(ui_comp_error_t *p_error, lv_obj_t *p_parent,
                         const ui_comp_error_cfg_t *p_cfg);
void ui_comp_error_destroy(ui_comp_error_t *p_error);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_ERROR_H */
