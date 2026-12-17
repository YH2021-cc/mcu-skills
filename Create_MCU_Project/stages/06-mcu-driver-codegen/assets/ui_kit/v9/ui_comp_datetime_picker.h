/**
 * @file    ui_comp_datetime_picker.h
 * @brief   LVGL v8 日期时间选择器
 */
#ifndef UI_COMP_DATETIME_PICKER_H
#define UI_COMP_DATETIME_PICKER_H

#include <stdint.h>
#include "lvgl.h"
#include "err.h"
#include "ui_comp_date_picker_panel.h"
#include "ui_comp_time_picker.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_datetime_picker_s ui_comp_datetime_picker_t;
typedef void (*ui_comp_datetime_picker_cb_t)(ui_comp_datetime_picker_t *p_picker,
                                              uint32_t year, uint32_t month,
                                              uint32_t day, uint32_t hour,
                                              uint32_t minute, void *p_ctx);

typedef struct {
    uint32_t year;
    uint32_t month;
    uint32_t day;
    uint32_t hour;
    uint32_t minute;
    ui_comp_datetime_picker_cb_t cb;
    void *p_ctx;
} ui_comp_datetime_picker_cfg_t;

struct ui_comp_datetime_picker_s {
    lv_obj_t *p_root;
    ui_comp_date_picker_panel_t date;
    ui_comp_time_picker_t time;
    uint32_t year;
    uint32_t month;
    uint32_t day;
    uint32_t hour;
    uint32_t minute;
    ui_comp_datetime_picker_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_datetime_picker_init(ui_comp_datetime_picker_t *p_picker,
                                   lv_obj_t *p_parent,
                                   const ui_comp_datetime_picker_cfg_t *p_cfg);
void ui_comp_datetime_picker_destroy(ui_comp_datetime_picker_t *p_picker);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_DATETIME_PICKER_H */
