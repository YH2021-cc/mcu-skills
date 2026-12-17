/**
 * @file    ui_comp_space.h
 * @brief   LVGL v8 间距容器组件
 */
#ifndef UI_COMP_SPACE_H
#define UI_COMP_SPACE_H

#include <stdbool.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_space_s ui_comp_space_t;

typedef struct {
    bool vertical;
    int32_t gap;
    int32_t width;      /* 0 -> 内容宽度 */
    int32_t height;     /* 0 -> 内容高度 */
} ui_comp_space_cfg_t;

struct ui_comp_space_s {
    lv_obj_t *p_root;
};

err_t ui_comp_space_init(ui_comp_space_t *p_space, lv_obj_t *p_parent,
                         const ui_comp_space_cfg_t *p_cfg);
void ui_comp_space_destroy(ui_comp_space_t *p_space);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_SPACE_H */
