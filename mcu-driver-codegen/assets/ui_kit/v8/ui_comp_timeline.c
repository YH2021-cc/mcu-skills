/**
 * @file    ui_comp_timeline.c
 * @brief   LVGL v8 时间线
 */
#include "ui_comp_timeline.h"
#include "ui_theme.h"

err_t ui_comp_timeline_init(ui_comp_timeline_t *p_timeline, lv_obj_t *p_parent,
                            const ui_comp_timeline_cfg_t *p_cfg)
{
    uint32_t i;

    if (p_timeline == NULL || p_parent == NULL || p_cfg == NULL ||
        p_cfg->p_items == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_timeline->p_root = lv_obj_create(p_parent);
    if (p_timeline->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_timeline->p_root);
    lv_obj_add_style(p_timeline->p_root, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_timeline->p_root, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_timeline->p_root, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(p_timeline->p_root, p_cfg->gap, 0);
    lv_obj_clear_flag(p_timeline->p_root, LV_OBJ_FLAG_SCROLLABLE);

    for (i = 0U; i < p_cfg->count; i++) {
        lv_obj_t *p_row = lv_obj_create(p_timeline->p_root);
        lv_obj_t *p_dot;
        lv_obj_t *p_content;
        lv_obj_t *p_title;
        lv_obj_t *p_text;
        lv_obj_t *p_time;
        if (p_row == NULL) {
            ui_comp_timeline_destroy(p_timeline);
            return ERR_NO_MEM;
        }
        lv_obj_remove_style_all(p_row);
        lv_obj_add_style(p_row, ui_theme_style(UI_STYLE_PLAIN),
                         LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_size(p_row, lv_pct(100), LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(p_row, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(p_row, 8, 0);
        lv_obj_clear_flag(p_row, LV_OBJ_FLAG_SCROLLABLE);

        p_dot = lv_obj_create(p_row);
        p_content = lv_obj_create(p_row);
        if (p_dot == NULL || p_content == NULL) {
            ui_comp_timeline_destroy(p_timeline);
            return ERR_NO_MEM;
        }
        lv_obj_remove_style_all(p_dot);
        lv_obj_add_style(p_dot, ui_theme_style(UI_STYLE_LED_ON),
                         LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_size(p_dot, 10, 10);
        lv_obj_clear_flag(p_dot, LV_OBJ_FLAG_SCROLLABLE);

        lv_obj_remove_style_all(p_content);
        lv_obj_add_style(p_content, ui_theme_style(UI_STYLE_PLAIN),
                         LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_flex_grow(p_content, 1);
        lv_obj_set_flex_flow(p_content, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(p_content, 2, 0);
        lv_obj_clear_flag(p_content, LV_OBJ_FLAG_SCROLLABLE);

        p_title = lv_label_create(p_content);
        p_text = lv_label_create(p_content);
        p_time = lv_label_create(p_content);
        if (p_title == NULL || p_text == NULL || p_time == NULL) {
            ui_comp_timeline_destroy(p_timeline);
            return ERR_NO_MEM;
        }
        lv_obj_remove_style_all(p_title);
        lv_obj_add_style(p_title, ui_theme_style(UI_STYLE_LABEL_BODY),
                         LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_label_set_text(p_title, (p_cfg->p_items[i].p_title == NULL) ? ""
                                                                    : p_cfg->p_items[i].p_title);
        lv_obj_remove_style_all(p_text);
        lv_obj_add_style(p_text, ui_theme_style(UI_STYLE_LABEL_BODY_MUTED),
                         LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_label_set_text(p_text, (p_cfg->p_items[i].p_text == NULL) ? ""
                                                                  : p_cfg->p_items[i].p_text);
        lv_obj_remove_style_all(p_time);
        lv_obj_add_style(p_time, ui_theme_style(UI_STYLE_LABEL_SMALL_MUTED),
                         LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_label_set_text(p_time, (p_cfg->p_items[i].p_time == NULL) ? ""
                                                                  : p_cfg->p_items[i].p_time);
    }
    return ERR_OK;
}

void ui_comp_timeline_destroy(ui_comp_timeline_t *p_timeline)
{
    if (p_timeline == NULL) {
        return;
    }
    if (p_timeline->p_root != NULL) {
        lv_obj_del(p_timeline->p_root);
        p_timeline->p_root = NULL;
    }
}
