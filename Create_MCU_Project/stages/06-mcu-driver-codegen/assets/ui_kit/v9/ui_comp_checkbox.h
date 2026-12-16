/**
 * @file    ui_comp_checkbox.h
 * @brief   LVGL v9 复选组件（lv_checkbox）
 */
#ifndef UI_COMP_CHECKBOX_H
#define UI_COMP_CHECKBOX_H

#include <stdbool.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_checkbox_s ui_comp_checkbox_t;
typedef void (*ui_comp_checkbox_cb_t)(ui_comp_checkbox_t *p_checkbox, void *p_ctx);

typedef struct {
    const char *p_text;
    bool checked;
    ui_comp_checkbox_cb_t cb;
    void *p_ctx;
} ui_comp_checkbox_cfg_t;

struct ui_comp_checkbox_s {
    lv_obj_t *p_root;
    ui_comp_checkbox_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_checkbox_init(ui_comp_checkbox_t *p_checkbox, lv_obj_t *p_parent,
                            const ui_comp_checkbox_cfg_t *p_cfg);
void ui_comp_checkbox_destroy(ui_comp_checkbox_t *p_checkbox);
void ui_comp_checkbox_set_checked(ui_comp_checkbox_t *p_checkbox, bool checked);
bool ui_comp_checkbox_get_checked(const ui_comp_checkbox_t *p_checkbox);
void ui_comp_checkbox_set_text(ui_comp_checkbox_t *p_checkbox, const char *p_text);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_CHECKBOX_H */
