/**
 * @file    ui_comp_splitter.h
 * @brief   LVGL v8 分隔面板组件
 */
#ifndef UI_COMP_SPLITTER_H
#define UI_COMP_SPLITTER_H

#include <stdbool.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_splitter_s ui_comp_splitter_t;

typedef struct {
    bool vertical;
    int32_t divider_size;   /* 0 -> 8 */
    int32_t ratio;          /* 0..1000，默认 500 */
    int32_t width;          /* 0 -> 100% */
    int32_t height;         /* 0 -> 100% */
} ui_comp_splitter_cfg_t;

struct ui_comp_splitter_s {
    lv_obj_t *p_root;
    lv_obj_t *p_pane_a;
    lv_obj_t *p_pane_b;
    lv_obj_t *p_divider;
    bool vertical;
    int32_t ratio;
};

err_t ui_comp_splitter_init(ui_comp_splitter_t *p_splitter, lv_obj_t *p_parent,
                            const ui_comp_splitter_cfg_t *p_cfg);
void ui_comp_splitter_destroy(ui_comp_splitter_t *p_splitter);
void ui_comp_splitter_set_ratio(ui_comp_splitter_t *p_splitter, int32_t ratio);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_SPLITTER_H */
