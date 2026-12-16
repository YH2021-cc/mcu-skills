/**
 * @file    ui_comp_metric.c
 * @brief   LVGL v8 读数组件
 */
#include "ui_comp_metric.h"
#include "ui_theme.h"

static ui_style_id_t ui_comp_metric_state_style(ui_comp_metric_state_t state)
{
    if (state == UI_COMP_METRIC_STATE_WARNING) {
        return UI_STYLE_LABEL_SMALL_WARNING;
    }
    if (state == UI_COMP_METRIC_STATE_DANGER) {
        return UI_STYLE_LABEL_SMALL_DANGER;
    }
    return UI_STYLE_LABEL_SMALL_PRIMARY;
}

static void ui_comp_metric_set_label(lv_obj_t *p_label, lv_style_t *p_style,
                                     const char *p_text)
{
    lv_obj_remove_style_all(p_label);
    lv_obj_add_style(p_label, p_style, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_label, (p_text == NULL) ? "" : p_text);
}

err_t ui_comp_metric_init(ui_comp_metric_t *p_metric, lv_obj_t *p_parent,
                          const ui_comp_metric_cfg_t *p_cfg)
{
    lv_obj_t *p_row;
    lv_style_t *p_style;

    if (p_metric == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }

    p_metric->p_root = lv_obj_create(p_parent);
    if (p_metric->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_style = ui_theme_style(UI_STYLE_METRIC);
    lv_obj_remove_style_all(p_metric->p_root);
    lv_obj_add_style(p_metric->p_root, p_style, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_metric->p_root, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_metric->p_root, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(p_metric->p_root, 2, 0);
    lv_obj_clear_flag(p_metric->p_root, LV_OBJ_FLAG_SCROLLABLE);

    p_metric->p_title = lv_label_create(p_metric->p_root);
    p_metric->state = UI_COMP_METRIC_STATE_NORMAL;
    if (p_metric->p_title == NULL) {
        lv_obj_del(p_metric->p_root);
        p_metric->p_root = NULL;
        return ERR_NO_MEM;
    }
    ui_comp_metric_set_label(p_metric->p_title,
                             ui_theme_style(UI_STYLE_LABEL_SMALL_MUTED),
                             p_cfg->p_title);

    p_row = lv_obj_create(p_metric->p_root);
    if (p_row == NULL) {
        lv_obj_del(p_metric->p_root);
        p_metric->p_root = NULL;
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_row);
    lv_obj_add_style(p_row, ui_theme_style(UI_STYLE_PLAIN), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_row, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_row, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(p_row, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(p_row, 4, 0);
    lv_obj_clear_flag(p_row, LV_OBJ_FLAG_SCROLLABLE);

    p_metric->p_value = lv_label_create(p_row);
    p_metric->p_unit = lv_label_create(p_row);
    p_metric->p_state = lv_label_create(p_metric->p_root);
    if (p_metric->p_value == NULL || p_metric->p_unit == NULL ||
        p_metric->p_state == NULL) {
        lv_obj_del(p_metric->p_root);
        p_metric->p_root = NULL;
        return ERR_NO_MEM;
    }

    ui_comp_metric_set_label(p_metric->p_value,
                             ui_theme_style(UI_STYLE_LABEL_LARGE),
                             p_cfg->p_value);
    ui_comp_metric_set_label(p_metric->p_unit,
                             ui_theme_style(UI_STYLE_LABEL_BODY_MUTED),
                             p_cfg->p_unit);
    ui_comp_metric_set_label(p_metric->p_state,
                             ui_theme_style(UI_STYLE_LABEL_SMALL_PRIMARY),
                             p_cfg->p_state);
    return ERR_OK;
}

void ui_comp_metric_destroy(ui_comp_metric_t *p_metric)
{
    if (p_metric == NULL) {
        return;
    }
    if (p_metric->p_root != NULL) {
        lv_obj_del(p_metric->p_root);
        p_metric->p_root = NULL;
    }
    p_metric->p_title = NULL;
    p_metric->p_value = NULL;
    p_metric->p_unit = NULL;
    p_metric->p_state = NULL;
}

void ui_comp_metric_set_value(ui_comp_metric_t *p_metric, const char *p_value)
{
    if (p_metric == NULL || p_metric->p_value == NULL) {
        return;
    }
    lv_label_set_text(p_metric->p_value, (p_value == NULL) ? "" : p_value);
}

void ui_comp_metric_set_state(ui_comp_metric_t *p_metric, const char *p_state,
                              ui_comp_metric_state_t state)
{
    lv_style_t *p_style;

    if (p_metric == NULL || p_metric->p_state == NULL) {
        return;
    }
    if (state != UI_COMP_METRIC_STATE_NORMAL &&
        state != UI_COMP_METRIC_STATE_WARNING &&
        state != UI_COMP_METRIC_STATE_DANGER) {
        return;
    }
    if (p_metric->state != state) {
        p_style = ui_theme_style(ui_comp_metric_state_style(p_metric->state));
        lv_obj_remove_style(p_metric->p_state, p_style, LV_PART_MAIN | LV_STATE_DEFAULT);
        p_style = ui_theme_style(ui_comp_metric_state_style(state));
        lv_obj_add_style(p_metric->p_state, p_style, LV_PART_MAIN | LV_STATE_DEFAULT);
        p_metric->state = state;
    }
    lv_label_set_text(p_metric->p_state, (p_state == NULL) ? "" : p_state);
}
