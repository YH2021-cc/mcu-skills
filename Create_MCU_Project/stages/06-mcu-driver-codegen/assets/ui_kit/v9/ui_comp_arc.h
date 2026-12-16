/**
 * @file    ui_comp_arc.h
 * @brief   LVGL v8 圆弧读数组件（lv_arc）
 */
#ifndef UI_COMP_ARC_H
#define UI_COMP_ARC_H

#include <stdint.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    lv_obj_t *p_root;
    lv_obj_t *p_value;
} ui_comp_arc_t;

typedef struct {
    int32_t min;
    int32_t max;
    int32_t value;
    int32_t width;          /* 0 -> 120 */
    int32_t height;         /* 0 -> 120 */
    const char *p_value_text;   /* 可选；NULL 时不创建中心读数 */
} ui_comp_arc_cfg_t;

err_t ui_comp_arc_init(ui_comp_arc_t *p_arc, lv_obj_t *p_parent,
                       const ui_comp_arc_cfg_t *p_cfg);
void ui_comp_arc_destroy(ui_comp_arc_t *p_arc);
void ui_comp_arc_set_value(ui_comp_arc_t *p_arc, int32_t value);
void ui_comp_arc_set_text(ui_comp_arc_t *p_arc, const char *p_text);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_ARC_H */
