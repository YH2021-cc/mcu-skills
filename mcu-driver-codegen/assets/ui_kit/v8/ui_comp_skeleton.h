/**
 * @file    ui_comp_skeleton.h
 * @brief   LVGL v8 骨架屏
 */
#ifndef UI_COMP_SKELETON_H
#define UI_COMP_SKELETON_H

#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_skeleton_s ui_comp_skeleton_t;

typedef struct {
    int32_t rows;       /* 0 -> 3 */
    int32_t height;     /* 0 -> 12 */
    int32_t gap;        /* 行间距 */
    int32_t width;      /* 0 -> 100% */
} ui_comp_skeleton_cfg_t;

struct ui_comp_skeleton_s {
    lv_obj_t *p_root;
};

err_t ui_comp_skeleton_init(ui_comp_skeleton_t *p_skeleton, lv_obj_t *p_parent,
                            const ui_comp_skeleton_cfg_t *p_cfg);
void ui_comp_skeleton_destroy(ui_comp_skeleton_t *p_skeleton);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_SKELETON_H */
