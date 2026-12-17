/**
 * @file    ui_comp_date_picker_panel.c
 * @brief   LVGL v8 日期选择面板
 */
#include "ui_comp_date_picker_panel.h"
#include "ui_theme.h"

static void ui_comp_date_picker_panel_calendar_cb(ui_comp_calendar_t *p_calendar,
                                                   const lv_calendar_date_t *p_date,
                                                   void *p_ctx)
{
    ui_comp_date_picker_panel_t *p_panel;

    (void)p_calendar;
    p_panel = (ui_comp_date_picker_panel_t *)p_ctx;
    if (p_panel != NULL && p_date != NULL && p_panel->cb != NULL) {
        p_panel->cb(p_panel, p_date->year, p_date->month, p_date->day,
                    p_panel->p_ctx);
    }
}

err_t ui_comp_date_picker_panel_init(ui_comp_date_picker_panel_t *p_panel,
                                     lv_obj_t *p_parent,
                                     const ui_comp_date_picker_panel_cfg_t *p_cfg)
{
    ui_comp_calendar_cfg_t calendar_cfg = {0};

    if (p_panel == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_panel->p_root = NULL;
    p_panel->calendar.p_root = NULL;
    p_panel->cb = p_cfg->cb;
    p_panel->p_ctx = p_cfg->p_ctx;
    calendar_cfg.year = p_cfg->year;
    calendar_cfg.month = p_cfg->month;
    calendar_cfg.day = p_cfg->day;
    calendar_cfg.cb = (p_cfg->cb == NULL) ? NULL
                                          : ui_comp_date_picker_panel_calendar_cb;
    calendar_cfg.p_ctx = p_panel;
    if (ui_comp_calendar_init(&p_panel->calendar, p_parent, &calendar_cfg) != ERR_OK) {
        return ERR_NO_MEM;
    }
    p_panel->p_root = p_panel->calendar.p_root;
    return ERR_OK;
}

void ui_comp_date_picker_panel_destroy(ui_comp_date_picker_panel_t *p_panel)
{
    if (p_panel == NULL) {
        return;
    }
    ui_comp_calendar_destroy(&p_panel->calendar);
    p_panel->p_root = NULL;
    p_panel->cb = NULL;
    p_panel->p_ctx = NULL;
}

void ui_comp_date_picker_panel_set_date(ui_comp_date_picker_panel_t *p_panel,
                                        uint32_t year, uint32_t month)
{
    if (p_panel == NULL) {
        return;
    }
    ui_comp_calendar_set_date(&p_panel->calendar, year, month);
}
