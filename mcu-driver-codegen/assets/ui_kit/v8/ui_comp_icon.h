/**
 * @file    ui_comp_icon.h
 * @brief   LVGL v8 图标组件
 */
#ifndef UI_COMP_ICON_H
#define UI_COMP_ICON_H

#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_icon_s ui_comp_icon_t;

typedef struct {
    const char *p_symbol;
} ui_comp_icon_cfg_t;

struct ui_comp_icon_s {
    lv_obj_t *p_root;
};

err_t ui_comp_icon_init(ui_comp_icon_t *p_icon, lv_obj_t *p_parent,
                        const ui_comp_icon_cfg_t *p_cfg);
void ui_comp_icon_destroy(ui_comp_icon_t *p_icon);
void ui_comp_icon_set_symbol(ui_comp_icon_t *p_icon, const char *p_symbol);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_ICON_H */
