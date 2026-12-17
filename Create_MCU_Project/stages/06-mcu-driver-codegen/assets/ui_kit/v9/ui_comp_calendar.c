/**
 * @file    ui_comp_calendar.c
 * @brief   LVGL v8 日历
 */
#include "ui_comp_calendar.h"
#include "ui_theme.h"

static void ui_comp_calendar_event_cb(lv_event_t *p_event)
{
    ui_comp_calendar_t *p_calendar;
    lv_calendar_date_t date;

    p_calendar = (ui_comp_calendar_t *)lv_event_get_user_data(p_event);
    if (p_calendar == NULL || p_calendar->p_root == NULL) {
        return;
    }
    date.year = 0U;
    date.month = 0U;
    date.day = 0U;
    (void)lv_calendar_get_pressed_date(p_calendar->p_root, &date);
    if (date.year != 0U && p_calendar->cb != NULL) {
        p_calendar->cb(p_calendar, &date, p_calendar->p_ctx);
    }
}

err_t ui_comp_calendar_init(ui_comp_calendar_t *p_calendar, lv_obj_t *p_parent,
                            const ui_comp_calendar_cfg_t *p_cfg)
{
    if (p_calendar == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_calendar->p_root = lv_calendar_create(p_parent);
    if (p_calendar->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_calendar->cb = p_cfg->cb;
    p_calendar->p_ctx = p_cfg->p_ctx;
    lv_obj_add_style(p_calendar->p_root, ui_theme_style(UI_STYLE_CARD),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_calendar_set_today_date(p_calendar->p_root, p_cfg->year, p_cfg->month,
                               p_cfg->day);
    lv_calendar_set_showed_date(p_calendar->p_root, p_cfg->year, p_cfg->month);
    if (p_cfg->cb != NULL) {
        lv_obj_add_event_cb(p_calendar->p_root, ui_comp_calendar_event_cb,
                            LV_EVENT_VALUE_CHANGED, p_calendar);
    }
    return ERR_OK;
}

void ui_comp_calendar_destroy(ui_comp_calendar_t *p_calendar)
{
    if (p_calendar == NULL) {
        return;
    }
    if (p_calendar->p_root != NULL) {
        lv_obj_del(p_calendar->p_root);
        p_calendar->p_root = NULL;
    }
    p_calendar->cb = NULL;
    p_calendar->p_ctx = NULL;
}

void ui_comp_calendar_set_date(ui_comp_calendar_t *p_calendar, uint32_t year,
                               uint32_t month)
{
    if (p_calendar == NULL || p_calendar->p_root == NULL) {
        return;
    }
    lv_calendar_set_showed_date(p_calendar->p_root, year, month);
}
