/**
 * @file    ui_comp_time_picker.c
 * @brief   LVGL v8 时间选择器
 */
#include <stdio.h>
#include "ui_comp_time_picker.h"
#include "ui_theme.h"

static void ui_comp_time_picker_update(ui_comp_time_picker_t *p_picker)
{
    if (p_picker == NULL) {
        return;
    }
    p_picker->value_hour = ui_comp_roller_get_selected(&p_picker->hour);
    p_picker->value_minute = ui_comp_roller_get_selected(&p_picker->minute);
}

static void ui_comp_time_picker_cb(ui_comp_roller_t *p_roller, void *p_ctx)
{
    ui_comp_time_picker_t *p_picker;

    (void)p_roller;
    p_picker = (ui_comp_time_picker_t *)p_ctx;
    if (p_picker == NULL) {
        return;
    }
    ui_comp_time_picker_update(p_picker);
    if (p_picker->cb != NULL) {
        p_picker->cb(p_picker, p_picker->value_hour, p_picker->value_minute,
                     p_picker->p_ctx);
    }
}

err_t ui_comp_time_picker_init(ui_comp_time_picker_t *p_picker, lv_obj_t *p_parent,
                               const ui_comp_time_picker_cfg_t *p_cfg)
{
    char hour_options[24U * 4U];
    char minute_options[60U * 4U];
    uint32_t i;
    ui_comp_roller_cfg_t roller_cfg = {0};

    if (p_picker == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    for (i = 0U; i < 24U; i++) {
        (void)snprintf(&hour_options[i * 3U], 4U, "%02u\n", (unsigned)i);
        if (i == 23U) {
            hour_options[i * 3U + 2U] = '\0';
        }
    }
    hour_options[24U * 3U - 1U] = '\0';
    for (i = 0U; i < 60U; i++) {
        (void)snprintf(&minute_options[i * 3U], 4U, "%02u\n", (unsigned)i);
        if (i == 59U) {
            minute_options[i * 3U + 2U] = '\0';
        }
    }
    minute_options[60U * 3U - 1U] = '\0';

    p_picker->p_root = lv_obj_create(p_parent);
    if (p_picker->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_picker->hour.p_root = NULL;
    p_picker->minute.p_root = NULL;
    p_picker->value_hour = p_cfg->hour % 24U;
    p_picker->value_minute = p_cfg->minute % 60U;
    p_picker->cb = p_cfg->cb;
    p_picker->p_ctx = p_cfg->p_ctx;
    lv_obj_remove_style_all(p_picker->p_root);
    lv_obj_add_style(p_picker->p_root, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_picker->p_root, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_picker->p_root, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(p_picker->p_root, LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(p_picker->p_root, 4, 0);
    lv_obj_clear_flag(p_picker->p_root, LV_OBJ_FLAG_SCROLLABLE);

    roller_cfg.p_options = hour_options;
    roller_cfg.selected = (uint16_t)p_picker->value_hour;
    roller_cfg.visible_rows = 3U;
    roller_cfg.width = 72;
    roller_cfg.height = 96;
    roller_cfg.cb = ui_comp_time_picker_cb;
    roller_cfg.p_ctx = p_picker;
    if (ui_comp_roller_init(&p_picker->hour, p_picker->p_root, &roller_cfg) != ERR_OK) {
        ui_comp_time_picker_destroy(p_picker);
        return ERR_NO_MEM;
    }
    lv_obj_t *p_colon = lv_label_create(p_picker->p_root);
    if (p_colon == NULL) {
        ui_comp_time_picker_destroy(p_picker);
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_colon);
    lv_obj_add_style(p_colon, ui_theme_style(UI_STYLE_LABEL_BODY),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_colon, ":");
    roller_cfg.p_options = minute_options;
    roller_cfg.selected = (uint16_t)p_picker->value_minute;
    if (ui_comp_roller_init(&p_picker->minute, p_picker->p_root, &roller_cfg) != ERR_OK) {
        ui_comp_time_picker_destroy(p_picker);
        return ERR_NO_MEM;
    }
    return ERR_OK;
}

void ui_comp_time_picker_destroy(ui_comp_time_picker_t *p_picker)
{
    if (p_picker == NULL) {
        return;
    }
    if (p_picker->p_root != NULL) {
        lv_obj_del(p_picker->p_root);
        p_picker->p_root = NULL;
    }
    p_picker->hour.p_root = NULL;
    p_picker->minute.p_root = NULL;
    p_picker->cb = NULL;
    p_picker->p_ctx = NULL;
}

void ui_comp_time_picker_set_time(ui_comp_time_picker_t *p_picker, uint32_t hour,
                                  uint32_t minute)
{
    if (p_picker == NULL) {
        return;
    }
    p_picker->value_hour = hour % 24U;
    p_picker->value_minute = minute % 60U;
    ui_comp_roller_set_selected(&p_picker->hour, (uint16_t)p_picker->value_hour);
    ui_comp_roller_set_selected(&p_picker->minute, (uint16_t)p_picker->value_minute);
}

void ui_comp_time_picker_get_time(const ui_comp_time_picker_t *p_picker,
                                  uint32_t *p_hour, uint32_t *p_minute)
{
    if (p_hour != NULL) {
        *p_hour = (p_picker == NULL) ? 0U : p_picker->value_hour;
    }
    if (p_minute != NULL) {
        *p_minute = (p_picker == NULL) ? 0U : p_picker->value_minute;
    }
}
