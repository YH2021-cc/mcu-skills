/**
 * @file    ui_comp_divider.h
 * @brief   LVGL v8 分割线组件
 */
#ifndef UI_COMP_DIVIDER_H
#define UI_COMP_DIVIDER_H

#include <stdbool.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_divider_s ui_comp_divider_t;

typedef struct {
    const char *p_text;     /* NULL -> 纯线条 */
    bool vertical;
    int32_t width;          /* 0 -> 100%（水平）或 1（垂直） */
    int32_t height;         /* 0 -> 1（水平）或 100%（垂直） */
} ui_comp_divider_cfg_t;

struct ui_comp_divider_s {
    lv_obj_t *p_root;
    lv_obj_t *p_line_a;
    lv_obj_t *p_line_b;
    lv_obj_t *p_label;
    bool vertical;
};

err_t ui_comp_divider_init(ui_comp_divider_t *p_divider, lv_obj_t *p_parent,
                           const ui_comp_divider_cfg_t *p_cfg);
void ui_comp_divider_destroy(ui_comp_divider_t *p_divider);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_DIVIDER_H */
