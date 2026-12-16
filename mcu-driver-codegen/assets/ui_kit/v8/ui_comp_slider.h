/**
 * @file    ui_comp_slider.h
 * @brief   LVGL v8 滑块组件（lv_slider）
 */
#ifndef UI_COMP_SLIDER_H
#define UI_COMP_SLIDER_H

#include <stdint.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_slider_s ui_comp_slider_t;
typedef void (*ui_comp_slider_cb_t)(ui_comp_slider_t *p_slider, void *p_ctx);

typedef struct {
    int32_t min;
    int32_t max;
    int32_t value;
    int32_t width;          /* 0 -> 160 */
    int32_t height;         /* 0 -> 16 */
    ui_comp_slider_cb_t cb;
    void *p_ctx;
} ui_comp_slider_cfg_t;

struct ui_comp_slider_s {
    lv_obj_t *p_root;
    ui_comp_slider_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_slider_init(ui_comp_slider_t *p_slider, lv_obj_t *p_parent,
                          const ui_comp_slider_cfg_t *p_cfg);
void ui_comp_slider_destroy(ui_comp_slider_t *p_slider);
void ui_comp_slider_set_value(ui_comp_slider_t *p_slider, int32_t value);
int32_t ui_comp_slider_get_value(const ui_comp_slider_t *p_slider);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_SLIDER_H */
