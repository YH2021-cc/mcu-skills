/**
 * @file    ui_comp_date_picker_panel.h
 * @brief   LVGL v8 日期选择面板
 */
#ifndef UI_COMP_DATE_PICKER_PANEL_H
#define UI_COMP_DATE_PICKER_PANEL_H

#include <stdint.h>
#include "lvgl.h"
#include "err.h"
#include "ui_comp_calendar.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_date_picker_panel_s ui_comp_date_picker_panel_t;
typedef void (*ui_comp_date_picker_cb_t)(ui_comp_date_picker_panel_t *p_panel,
                                          uint32_t year, uint32_t month,
                                          uint32_t day, void *p_ctx);

typedef struct {
    uint32_t year;
    uint32_t month;
    uint32_t day;
    ui_comp_date_picker_cb_t cb;
    void *p_ctx;
} ui_comp_date_picker_panel_cfg_t;

struct ui_comp_date_picker_panel_s {
    lv_obj_t *p_root;
    ui_comp_calendar_t calendar;
    ui_comp_date_picker_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_date_picker_panel_init(ui_comp_date_picker_panel_t *p_panel,
                                     lv_obj_t *p_parent,
                                     const ui_comp_date_picker_panel_cfg_t *p_cfg);
void ui_comp_date_picker_panel_destroy(ui_comp_date_picker_panel_t *p_panel);
void ui_comp_date_picker_panel_set_date(ui_comp_date_picker_panel_t *p_panel,
                                        uint32_t year, uint32_t month);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_DATE_PICKER_PANEL_H */
