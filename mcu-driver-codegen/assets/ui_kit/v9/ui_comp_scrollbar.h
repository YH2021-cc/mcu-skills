/**
 * @file    ui_comp_scrollbar.h
 * @brief   LVGL v8 自定义滚动指示器
 */
#ifndef UI_COMP_SCROLLBAR_H
#define UI_COMP_SCROLLBAR_H

#include <stdbool.h>
#include <stdint.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_scrollbar_s ui_comp_scrollbar_t;

typedef struct {
    bool vertical;
    int32_t min;
    int32_t max;
    int32_t value;
    int32_t width;      /* 0 -> 8（垂直）或 160（水平） */
    int32_t height;     /* 0 -> 120（垂直）或 8（水平） */
} ui_comp_scrollbar_cfg_t;

struct ui_comp_scrollbar_s {
    lv_obj_t *p_root;
    lv_obj_t *p_thumb;
    int32_t min;
    int32_t max;
    int32_t value;
    bool vertical;
};

err_t ui_comp_scrollbar_init(ui_comp_scrollbar_t *p_scrollbar, lv_obj_t *p_parent,
                             const ui_comp_scrollbar_cfg_t *p_cfg);
void ui_comp_scrollbar_destroy(ui_comp_scrollbar_t *p_scrollbar);
void ui_comp_scrollbar_set_value(ui_comp_scrollbar_t *p_scrollbar, int32_t value);
int32_t ui_comp_scrollbar_get_value(const ui_comp_scrollbar_t *p_scrollbar);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_SCROLLBAR_H */
