/**
 * @file    ui_comp_status_bar.h
 * @brief   LVGL v9 状态栏组件
 */
#ifndef UI_COMP_STATUS_BAR_H
#define UI_COMP_STATUS_BAR_H

#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    lv_obj_t *p_root;
    lv_obj_t *p_left;
    lv_obj_t *p_right;
} ui_comp_status_bar_t;

typedef struct {
    const char *p_left;     /* 页面/场景名；NULL 表示空 */
    const char *p_right;    /* 时间/状态；NULL 表示空 */
} ui_comp_status_bar_cfg_t;

err_t ui_comp_status_bar_init(ui_comp_status_bar_t *p_bar, lv_obj_t *p_parent,
                              const ui_comp_status_bar_cfg_t *p_cfg);
void ui_comp_status_bar_destroy(ui_comp_status_bar_t *p_bar);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_STATUS_BAR_H */
