/**
 * @file    ui_comp_chart.h
 * @brief   LVGL v8 折线图组件（lv_chart）
 */
#ifndef UI_COMP_CHART_H
#define UI_COMP_CHART_H

#include <stdint.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    lv_obj_t *p_root;
    lv_chart_series_t *p_series;
} ui_comp_chart_t;

typedef struct {
    int32_t min;
    int32_t max;
    uint16_t point_count;       /* 0 -> 10 */
    const int32_t *p_values;    /* 可选 */
    uint16_t value_count;
    int32_t width;              /* 0 -> 160 */
    int32_t height;             /* 0 -> 100 */
} ui_comp_chart_cfg_t;

err_t ui_comp_chart_init(ui_comp_chart_t *p_chart, lv_obj_t *p_parent,
                         const ui_comp_chart_cfg_t *p_cfg);
void ui_comp_chart_destroy(ui_comp_chart_t *p_chart);
void ui_comp_chart_set_next(ui_comp_chart_t *p_chart, int32_t value);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_CHART_H */
