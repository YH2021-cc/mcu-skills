/**
 * @file    ui_comp_cascader.h
 * @brief   LVGL v8 Cascader alias to dropdown path select
 */
#ifndef UI_COMP_CASCADER_H
#define UI_COMP_CASCADER_H

#include "ui_comp_dropdown.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef ui_comp_dropdown_t ui_comp_cascader_t;
typedef ui_comp_dropdown_cfg_t ui_comp_cascader_cfg_t;
typedef ui_comp_dropdown_cb_t ui_comp_cascader_cb_t;
#define ui_comp_cascader_init ui_comp_dropdown_init
#define ui_comp_cascader_destroy ui_comp_dropdown_destroy
#define ui_comp_cascader_set_selected ui_comp_dropdown_set_selected
#define ui_comp_cascader_get_selected ui_comp_dropdown_get_selected

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_CASCADER_H */
