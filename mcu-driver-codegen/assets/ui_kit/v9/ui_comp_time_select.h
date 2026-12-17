/**
 * @file    ui_comp_time_select.h
 * @brief   LVGL v8 TimeSelect alias to dropdown
 */
#ifndef UI_COMP_TIME_SELECT_H
#define UI_COMP_TIME_SELECT_H

#include "ui_comp_dropdown.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef ui_comp_dropdown_t ui_comp_time_select_t;
typedef ui_comp_dropdown_cfg_t ui_comp_time_select_cfg_t;
typedef ui_comp_dropdown_cb_t ui_comp_time_select_cb_t;
#define ui_comp_time_select_init ui_comp_dropdown_init
#define ui_comp_time_select_destroy ui_comp_dropdown_destroy
#define ui_comp_time_select_set_selected ui_comp_dropdown_set_selected
#define ui_comp_time_select_get_selected ui_comp_dropdown_get_selected

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_TIME_SELECT_H */
