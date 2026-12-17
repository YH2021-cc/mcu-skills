/**
 * @file    ui_comp_calendar.h
 * @brief   LVGL v8 日历
 */
#ifndef UI_COMP_CALENDAR_H
#define UI_COMP_CALENDAR_H

#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_calendar_s ui_comp_calendar_t;
typedef void (*ui_comp_calendar_cb_t)(ui_comp_calendar_t *p_calendar,
                                       const lv_calendar_date_t *p_date,
                                       void *p_ctx);

typedef struct {
    uint32_t year;
    uint32_t month;
    uint32_t day;
    ui_comp_calendar_cb_t cb;
    void *p_ctx;
} ui_comp_calendar_cfg_t;

struct ui_comp_calendar_s {
    lv_obj_t *p_root;
    ui_comp_calendar_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_calendar_init(ui_comp_calendar_t *p_calendar, lv_obj_t *p_parent,
                            const ui_comp_calendar_cfg_t *p_cfg);
void ui_comp_calendar_destroy(ui_comp_calendar_t *p_calendar);
void ui_comp_calendar_set_date(ui_comp_calendar_t *p_calendar, uint32_t year,
                               uint32_t month);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_CALENDAR_H */
