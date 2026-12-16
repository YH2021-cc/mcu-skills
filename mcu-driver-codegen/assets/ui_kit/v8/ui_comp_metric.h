/**
 * @file    ui_comp_metric.h
 * @brief   LVGL v8 读数组件
 */
#ifndef UI_COMP_METRIC_H
#define UI_COMP_METRIC_H

#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    UI_COMP_METRIC_STATE_NORMAL = 0,
    UI_COMP_METRIC_STATE_WARNING,
    UI_COMP_METRIC_STATE_DANGER
} ui_comp_metric_state_t;

typedef struct {
    lv_obj_t *p_root;
    lv_obj_t *p_title;
    lv_obj_t *p_value;
    lv_obj_t *p_unit;
    lv_obj_t *p_state;
    ui_comp_metric_state_t state;
} ui_comp_metric_t;

typedef struct {
    const char *p_title;
    const char *p_value;
    const char *p_unit;
    const char *p_state;
} ui_comp_metric_cfg_t;

err_t ui_comp_metric_init(ui_comp_metric_t *p_metric, lv_obj_t *p_parent,
                          const ui_comp_metric_cfg_t *p_cfg);
void ui_comp_metric_destroy(ui_comp_metric_t *p_metric);
void ui_comp_metric_set_value(ui_comp_metric_t *p_metric, const char *p_value);
void ui_comp_metric_set_state(ui_comp_metric_t *p_metric, const char *p_state,
                              ui_comp_metric_state_t state);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_METRIC_H */
