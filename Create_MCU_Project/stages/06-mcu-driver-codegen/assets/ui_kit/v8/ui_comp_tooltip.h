/**
 * @file    ui_comp_tooltip.h
 * @brief   LVGL v8 提示气泡组件
 */
#ifndef UI_COMP_TOOLTIP_H
#define UI_COMP_TOOLTIP_H

#include <stdbool.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    lv_obj_t *p_root;
    lv_obj_t *p_label;
} ui_comp_tooltip_t;

typedef struct {
    const char *p_text;
    bool visible;
    int32_t width;          /* 0 -> 160 */
    int32_t height;         /* 0 -> 36 */
} ui_comp_tooltip_cfg_t;

err_t ui_comp_tooltip_init(ui_comp_tooltip_t *p_tooltip, lv_obj_t *p_parent,
                           const ui_comp_tooltip_cfg_t *p_cfg);
void ui_comp_tooltip_destroy(ui_comp_tooltip_t *p_tooltip);
void ui_comp_tooltip_show(ui_comp_tooltip_t *p_tooltip);
void ui_comp_tooltip_hide(ui_comp_tooltip_t *p_tooltip);
void ui_comp_tooltip_set_text(ui_comp_tooltip_t *p_tooltip, const char *p_text);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_TOOLTIP_H */
