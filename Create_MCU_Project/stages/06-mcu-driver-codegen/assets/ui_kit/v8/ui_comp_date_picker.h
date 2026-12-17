/**
 * @file    ui_comp_date_picker.h
 * @brief   LVGL v8 DatePicker alias to date panel
 */
#ifndef UI_COMP_DATE_PICKER_H
#define UI_COMP_DATE_PICKER_H

#include "ui_comp_date_picker_panel.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef ui_comp_date_picker_panel_t ui_comp_date_picker_t;
typedef ui_comp_date_picker_panel_cfg_t ui_comp_date_picker_cfg_t;
typedef ui_comp_date_picker_cb_t ui_comp_date_picker_cb_t;
#define ui_comp_date_picker_init ui_comp_date_picker_panel_init
#define ui_comp_date_picker_destroy ui_comp_date_picker_panel_destroy
#define ui_comp_date_picker_set_date ui_comp_date_picker_panel_set_date

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_DATE_PICKER_H */
