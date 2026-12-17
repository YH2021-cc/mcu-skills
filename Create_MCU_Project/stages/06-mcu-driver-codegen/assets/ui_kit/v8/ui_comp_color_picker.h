/**
 * @file    ui_comp_color_picker.h
 * @brief   LVGL v8 ColorPicker alias to panel
 */
#ifndef UI_COMP_COLOR_PICKER_H
#define UI_COMP_COLOR_PICKER_H

#include "ui_comp_color_picker_panel.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef ui_comp_color_picker_panel_t ui_comp_color_picker_t;
typedef ui_comp_color_picker_panel_cfg_t ui_comp_color_picker_cfg_t;
typedef ui_comp_color_picker_cb_t ui_comp_color_picker_cb_t;
#define ui_comp_color_picker_init ui_comp_color_picker_panel_init
#define ui_comp_color_picker_destroy ui_comp_color_picker_panel_destroy
#define ui_comp_color_picker_set_color ui_comp_color_picker_panel_set_color
#define ui_comp_color_picker_get_color ui_comp_color_picker_panel_get_color

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_COLOR_PICKER_H */
