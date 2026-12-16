/**
 * @file    ui_comp_progress.h
 * @brief   LVGL v8 进度条组件（lv_bar）
 */
#ifndef UI_COMP_PROGRESS_H
#define UI_COMP_PROGRESS_H

#include <stdint.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    lv_obj_t *p_root;
} ui_comp_progress_t;

typedef struct {
    int32_t min;
    int32_t max;
    int32_t value;
    int32_t width;          /* 0 -> 160 */
    int32_t height;         /* 0 -> 8 */
} ui_comp_progress_cfg_t;

err_t ui_comp_progress_init(ui_comp_progress_t *p_progress, lv_obj_t *p_parent,
                            const ui_comp_progress_cfg_t *p_cfg);
void ui_comp_progress_destroy(ui_comp_progress_t *p_progress);
void ui_comp_progress_set_value(ui_comp_progress_t *p_progress, int32_t value);
int32_t ui_comp_progress_get_value(const ui_comp_progress_t *p_progress);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_PROGRESS_H */
