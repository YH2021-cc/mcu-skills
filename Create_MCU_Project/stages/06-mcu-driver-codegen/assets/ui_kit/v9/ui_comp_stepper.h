/**
 * @file    ui_comp_stepper.h
 * @brief   LVGL v9 数值步进组件
 */
#ifndef UI_COMP_STEPPER_H
#define UI_COMP_STEPPER_H

#include <stdint.h>
#include "lvgl.h"
#include "err.h"
#include "ui_comp_button.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_stepper_s ui_comp_stepper_t;
typedef void (*ui_comp_stepper_cb_t)(ui_comp_stepper_t *p_stepper, void *p_ctx);

typedef struct {
    int32_t min;
    int32_t max;
    int32_t value;
    int32_t step;           /* 0 -> 1 */
    int32_t width;          /* 0 -> 140 */
    int32_t height;         /* 0 -> 44 */
    ui_comp_stepper_cb_t cb;
    void *p_ctx;
} ui_comp_stepper_cfg_t;

struct ui_comp_stepper_s {
    lv_obj_t *p_root;
    lv_obj_t *p_label;
    ui_comp_button_t minus;
    ui_comp_button_t plus;
    int32_t min;
    int32_t max;
    int32_t value;
    int32_t step;
    ui_comp_stepper_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_stepper_init(ui_comp_stepper_t *p_stepper, lv_obj_t *p_parent,
                           const ui_comp_stepper_cfg_t *p_cfg);
void ui_comp_stepper_destroy(ui_comp_stepper_t *p_stepper);
void ui_comp_stepper_set_value(ui_comp_stepper_t *p_stepper, int32_t value);
int32_t ui_comp_stepper_get_value(const ui_comp_stepper_t *p_stepper);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_STEPPER_H */
