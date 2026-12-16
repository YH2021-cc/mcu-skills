/**
 * @file    ui_comp_spinner.h
 * @brief   LVGL v9 加载指示组件（lv_spinner）
 */
#ifndef UI_COMP_SPINNER_H
#define UI_COMP_SPINNER_H

#include <stdint.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    lv_obj_t *p_root;
} ui_comp_spinner_t;

typedef struct {
    int32_t size;           /* 0 -> 40 */
    uint32_t time;          /* 0 -> 1000 ms */
    uint32_t arc_sweep;     /* 0 -> 60 degree */
} ui_comp_spinner_cfg_t;

err_t ui_comp_spinner_init(ui_comp_spinner_t *p_spinner, lv_obj_t *p_parent,
                           const ui_comp_spinner_cfg_t *p_cfg);
void ui_comp_spinner_destroy(ui_comp_spinner_t *p_spinner);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_SPINNER_H */
