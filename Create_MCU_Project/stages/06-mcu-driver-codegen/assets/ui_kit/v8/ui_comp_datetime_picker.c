/**
 * @file    ui_comp_datetime_picker.c
 * @brief   LVGL v8 日期时间选择器
 */
#include "ui_comp_datetime_picker.h"
#include "ui_theme.h"

static void ui_comp_datetime_picker_notify(ui_comp_datetime_picker_t *p_picker)
{
    if (p_picker != NULL && p_picker->cb != NULL) {
        p_picker->cb(p_picker, p_picker->year, p_picker->month, p_picker->day,
                     p_picker->hour, p_picker->minute, p_picker->p_ctx);
    }
}

static void ui_comp_datetime_picker_date_cb(ui_comp_date_picker_panel_t *p_panel,
                                             uint32_t year, uint32_t month,
                                             uint32_t day, void *p_ctx)
{
    ui_comp_datetime_picker_t *p_picker;

    (void)p_panel;
    p_picker = (ui_comp_datetime_picker_t *)p_ctx;
    if (p_picker == NULL) {
        return;
    }
    p_picker->year = year;
    p_picker->month = month;
    p_picker->day = day;
    ui_comp_datetime_picker_notify(p_picker);
}

static void ui_comp_datetime_picker_time_cb(ui_comp_time_picker_t *p_time,
                                             uint32_t hour, uint32_t minute,
                                             void *p_ctx)
{
    ui_comp_datetime_picker_t *p_picker;

    (void)p_time;
    p_picker = (ui_comp_datetime_picker_t *)p_ctx;
    if (p_picker == NULL) {
        return;
    }
    p_picker->hour = hour;
    p_picker->minute = minute;
    ui_comp_datetime_picker_notify(p_picker);
}

err_t ui_comp_datetime_picker_init(ui_comp_datetime_picker_t *p_picker,
                                   lv_obj_t *p_parent,
                                   const ui_comp_datetime_picker_cfg_t *p_cfg)
{
    ui_comp_date_picker_panel_cfg_t date_cfg = {0};
    ui_comp_time_picker_cfg_t time_cfg = {0};

    if (p_picker == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_picker->year = p_cfg->year;
    p_picker->month = p_cfg->month;
    p_picker->day = p_cfg->day;
    p_picker->hour = p_cfg->hour;
    p_picker->minute = p_cfg->minute;
    p_picker->cb = p_cfg->cb;
    p_picker->p_ctx = p_cfg->p_ctx;
    p_picker->p_root = lv_obj_create(p_parent);
    if (p_picker->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_picker->p_root);
    lv_obj_add_style(p_picker->p_root, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_picker->p_root, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_picker->p_root, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(p_picker->p_root, 8, 0);
    lv_obj_clear_flag(p_picker->p_root, LV_OBJ_FLAG_SCROLLABLE);

    date_cfg.year = p_cfg->year;
    date_cfg.month = p_cfg->month;
    date_cfg.day = p_cfg->day;
    date_cfg.cb = ui_comp_datetime_picker_date_cb;
    date_cfg.p_ctx = p_picker;
    if (ui_comp_date_picker_panel_init(&p_picker->date, p_picker->p_root,
                                       &date_cfg) != ERR_OK) {
        ui_comp_datetime_picker_destroy(p_picker);
        return ERR_NO_MEM;
    }
    time_cfg.hour = p_cfg->hour;
    time_cfg.minute = p_cfg->minute;
    time_cfg.cb = ui_comp_datetime_picker_time_cb;
    time_cfg.p_ctx = p_picker;
    if (ui_comp_time_picker_init(&p_picker->time, p_picker->p_root,
                                 &time_cfg) != ERR_OK) {
        ui_comp_datetime_picker_destroy(p_picker);
        return ERR_NO_MEM;
    }
    return ERR_OK;
}

void ui_comp_datetime_picker_destroy(ui_comp_datetime_picker_t *p_picker)
{
    if (p_picker == NULL) {
        return;
    }
    if (p_picker->p_root != NULL) {
        lv_obj_del(p_picker->p_root);
        p_picker->p_root = NULL;
    }
    p_picker->date.p_root = NULL;
    p_picker->date.calendar.p_root = NULL;
    p_picker->time.p_root = NULL;
    p_picker->time.hour.p_root = NULL;
    p_picker->time.minute.p_root = NULL;
    p_picker->cb = NULL;
    p_picker->p_ctx = NULL;
}
