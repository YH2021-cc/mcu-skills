/**
 * @file    ui_comp_result.h
 * @brief   LVGL v8 结果页
 */
#ifndef UI_COMP_RESULT_H
#define UI_COMP_RESULT_H

#include "lvgl.h"
#include "err.h"
#include "ui_comp_button.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_result_s ui_comp_result_t;
typedef void (*ui_comp_result_cb_t)(ui_comp_result_t *p_result, void *p_ctx);

typedef struct {
    const char *p_title;
    const char *p_description;
    const char *p_action_text;  /* NULL -> 无操作按钮 */
    ui_comp_result_cb_t cb;
    void *p_ctx;
} ui_comp_result_cfg_t;

struct ui_comp_result_s {
    lv_obj_t *p_root;
    ui_comp_button_t action;
    ui_comp_result_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_result_init(ui_comp_result_t *p_result, lv_obj_t *p_parent,
                          const ui_comp_result_cfg_t *p_cfg);
void ui_comp_result_destroy(ui_comp_result_t *p_result);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_RESULT_H */
