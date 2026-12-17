/**
 * @file    ui_comp_form.h
 * @brief   LVGL v8 表单容器
 */
#ifndef UI_COMP_FORM_H
#define UI_COMP_FORM_H

#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_form_s ui_comp_form_t;

typedef struct {
    int32_t width;      /* 0 -> 100% */
    int32_t height;     /* 0 -> 内容高度 */
    int32_t gap;
} ui_comp_form_cfg_t;

struct ui_comp_form_s {
    lv_obj_t *p_root;
};

err_t ui_comp_form_init(ui_comp_form_t *p_form, lv_obj_t *p_parent,
                        const ui_comp_form_cfg_t *p_cfg);
void ui_comp_form_destroy(ui_comp_form_t *p_form);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_FORM_H */
