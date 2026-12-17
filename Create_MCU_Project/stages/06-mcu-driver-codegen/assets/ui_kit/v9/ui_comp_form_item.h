/**
 * @file    ui_comp_form_item.h
 * @brief   LVGL v8 表单项
 */
#ifndef UI_COMP_FORM_ITEM_H
#define UI_COMP_FORM_ITEM_H

#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_form_item_s ui_comp_form_item_t;

typedef struct {
    const char *p_label;
    const char *p_error;    /* NULL -> 隐藏错误行 */
    int32_t gap;
} ui_comp_form_item_cfg_t;

struct ui_comp_form_item_s {
    lv_obj_t *p_root;
    lv_obj_t *p_label;
    lv_obj_t *p_body;
    lv_obj_t *p_error;
};

err_t ui_comp_form_item_init(ui_comp_form_item_t *p_item, lv_obj_t *p_parent,
                             const ui_comp_form_item_cfg_t *p_cfg);
void ui_comp_form_item_destroy(ui_comp_form_item_t *p_item);
void ui_comp_form_item_set_label(ui_comp_form_item_t *p_item, const char *p_label);
void ui_comp_form_item_set_error(ui_comp_form_item_t *p_item, const char *p_error);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_FORM_ITEM_H */
