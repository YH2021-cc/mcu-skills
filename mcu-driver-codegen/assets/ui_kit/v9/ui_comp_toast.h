/**
 * @file    ui_comp_toast.h
 * @brief   LVGL v9 Toast 提示组件
 */
#ifndef UI_COMP_TOAST_H
#define UI_COMP_TOAST_H

#include <stdbool.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    lv_obj_t *p_root;
    lv_obj_t *p_label;
} ui_comp_toast_t;

typedef struct {
    const char *p_text;
    bool visible;
    int32_t width;          /* 0 -> 200 */
    int32_t height;         /* 0 -> 36 */
} ui_comp_toast_cfg_t;

err_t ui_comp_toast_init(ui_comp_toast_t *p_toast, lv_obj_t *p_parent,
                         const ui_comp_toast_cfg_t *p_cfg);
void ui_comp_toast_destroy(ui_comp_toast_t *p_toast);
void ui_comp_toast_show(ui_comp_toast_t *p_toast);
void ui_comp_toast_hide(ui_comp_toast_t *p_toast);
void ui_comp_toast_set_text(ui_comp_toast_t *p_toast, const char *p_text);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_TOAST_H */
