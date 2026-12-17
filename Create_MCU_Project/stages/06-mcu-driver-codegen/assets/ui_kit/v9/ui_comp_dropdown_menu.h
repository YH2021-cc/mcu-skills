/**
 * @file    ui_comp_dropdown_menu.h
 * @brief   LVGL v8 Dropdown menu alias to menu
 */
#ifndef UI_COMP_DROPDOWN_MENU_H
#define UI_COMP_DROPDOWN_MENU_H

#include "ui_comp_menu.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef ui_comp_menu_t ui_comp_dropdown_menu_t;
typedef ui_comp_menu_cfg_t ui_comp_dropdown_menu_cfg_t;
typedef ui_comp_menu_cb_t ui_comp_dropdown_menu_cb_t;
#define ui_comp_dropdown_menu_init ui_comp_menu_init
#define ui_comp_dropdown_menu_destroy ui_comp_menu_destroy

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_DROPDOWN_MENU_H */
