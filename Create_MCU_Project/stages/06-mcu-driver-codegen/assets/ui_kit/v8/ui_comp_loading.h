/**
 * @file    ui_comp_loading.h
 * @brief   LVGL v8 加载状态组件（spinner + 文案）
 */
#ifndef UI_COMP_LOADING_H
#define UI_COMP_LOADING_H

#include "lvgl.h"
#include "err.h"
#include "ui_comp_spinner.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    lv_obj_t *p_root;
    ui_comp_spinner_t spinner;
    lv_obj_t *p_label;
} ui_comp_loading_t;

typedef struct {
    const char *p_text;
    int32_t spinner_size;   /* 0 -> 40 */
} ui_comp_loading_cfg_t;

err_t ui_comp_loading_init(ui_comp_loading_t *p_loading, lv_obj_t *p_parent,
                           const ui_comp_loading_cfg_t *p_cfg);
void ui_comp_loading_destroy(ui_comp_loading_t *p_loading);
void ui_comp_loading_set_text(ui_comp_loading_t *p_loading, const char *p_text);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_LOADING_H */
