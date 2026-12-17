/**
 * @file    ui_comp_popover.h
 * @brief   LVGL v8 浮层
 */
#ifndef UI_COMP_POPOVER_H
#define UI_COMP_POPOVER_H

#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_popover_s ui_comp_popover_t;

typedef struct {
    const char *p_text;
    int32_t width;      /* 0 -> 200 */
    int32_t height;     /* 0 -> 内容高度 */
} ui_comp_popover_cfg_t;

struct ui_comp_popover_s {
    lv_obj_t *p_root;
    lv_obj_t *p_label;
    bool visible;
};

err_t ui_comp_popover_init(ui_comp_popover_t *p_popover, lv_obj_t *p_parent,
                           const ui_comp_popover_cfg_t *p_cfg);
void ui_comp_popover_destroy(ui_comp_popover_t *p_popover);
void ui_comp_popover_show(ui_comp_popover_t *p_popover);
void ui_comp_popover_hide(ui_comp_popover_t *p_popover);
void ui_comp_popover_set_text(ui_comp_popover_t *p_popover, const char *p_text);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_POPOVER_H */
