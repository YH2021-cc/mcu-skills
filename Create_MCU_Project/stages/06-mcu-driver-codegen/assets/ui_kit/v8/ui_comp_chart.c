/**
 * @file    ui_comp_chart.c
 * @brief   LVGL v8 折线图组件（lv_chart）
 */
#include "ui_comp_chart.h"
#include "ui_theme.h"

err_t ui_comp_chart_init(ui_comp_chart_t *p_chart, lv_obj_t *p_parent,
                         const ui_comp_chart_cfg_t *p_cfg)
{
    uint16_t i;
    uint16_t count;
    uint16_t limit;

    if (p_chart == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    if (p_cfg->min >= p_cfg->max) {
        return ERR_INVALID_PARAM;
    }

    p_chart->p_root = lv_chart_create(p_parent);
    if (p_chart->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_chart->p_root);
    lv_obj_add_style(p_chart->p_root, ui_theme_style(UI_STYLE_CHART),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(p_chart->p_root, ui_theme_style(UI_STYLE_CHART_SERIES),
                     LV_PART_ITEMS | LV_STATE_DEFAULT);
    lv_obj_add_style(p_chart->p_root, ui_theme_style(UI_STYLE_CHART_TICKS),
                     LV_PART_TICKS | LV_STATE_DEFAULT);
    lv_obj_set_size(p_chart->p_root, (p_cfg->width == 0) ? 160 : p_cfg->width,
                    (p_cfg->height == 0) ? 100 : p_cfg->height);
    lv_chart_set_type(p_chart->p_root, LV_CHART_TYPE_LINE);
    lv_chart_set_point_count(p_chart->p_root,
                             (p_cfg->point_count == 0U) ? 10U : p_cfg->point_count);
    lv_chart_set_range(p_chart->p_root, LV_CHART_AXIS_PRIMARY_Y,
                       p_cfg->min, p_cfg->max);
    lv_chart_set_div_line_count(p_chart->p_root, 3, 4);
    p_chart->p_series = lv_chart_add_series(p_chart->p_root,
                                            ui_theme_color(UI_COLOR_PRIMARY),
                                            LV_CHART_AXIS_PRIMARY_Y);
    if (p_chart->p_series == NULL) {
        lv_obj_del(p_chart->p_root);
        p_chart->p_root = NULL;
        return ERR_NO_MEM;
    }

    if (p_cfg->p_values != NULL && p_cfg->value_count > 0U) {
        count = p_cfg->value_count;
        limit = (p_cfg->point_count == 0U) ? 10U : p_cfg->point_count;
        if (count > limit) {
            count = limit;
        }
        for (i = 0U; i < count; i++) {
            lv_chart_set_next_value(p_chart->p_root, p_chart->p_series,
                                    p_cfg->p_values[i]);
        }
        lv_chart_refresh(p_chart->p_root);
    }
    return ERR_OK;
}

void ui_comp_chart_destroy(ui_comp_chart_t *p_chart)
{
    if (p_chart == NULL) {
        return;
    }
    if (p_chart->p_root != NULL) {
        lv_obj_del(p_chart->p_root);
        p_chart->p_root = NULL;
    }
    p_chart->p_series = NULL;
}

void ui_comp_chart_set_next(ui_comp_chart_t *p_chart, int32_t value)
{
    if (p_chart == NULL || p_chart->p_root == NULL || p_chart->p_series == NULL) {
        return;
    }
    lv_chart_set_next_value(p_chart->p_root, p_chart->p_series, value);
    lv_chart_refresh(p_chart->p_root);
}
