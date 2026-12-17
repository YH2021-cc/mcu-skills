/**
 * @file    ui_comp_container.h
 * @brief   LVGL v8 布局容器组件
 */
#ifndef UI_COMP_CONTAINER_H
#define UI_COMP_CONTAINER_H

#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_container_s ui_comp_container_t;

typedef struct {
    const char *p_header;
    const char *p_footer;
    int32_t width;      /* 0 -> 100% */
    int32_t height;     /* 0 -> 100% */
    int32_t gap;
} ui_comp_container_cfg_t;

struct ui_comp_container_s {
    lv_obj_t *p_root;
    lv_obj_t *p_header;
    lv_obj_t *p_body;
    lv_obj_t *p_footer;
};

err_t ui_comp_container_init(ui_comp_container_t *p_container, lv_obj_t *p_parent,
                             const ui_comp_container_cfg_t *p_cfg);
void ui_comp_container_destroy(ui_comp_container_t *p_container);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_CONTAINER_H */
