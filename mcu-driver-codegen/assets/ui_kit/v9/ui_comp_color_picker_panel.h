/**
 * @file    ui_comp_color_picker_panel.h
 * @brief   LVGL v8 颜色选择面板（RGB 滑块）
 */
#ifndef UI_COMP_COLOR_PICKER_PANEL_H
#define UI_COMP_COLOR_PICKER_PANEL_H

#include <stdint.h>
#include "lvgl.h"
#include "err.h"
#include "ui_comp_slider.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_color_picker_panel_s ui_comp_color_picker_panel_t;
typedef void (*ui_comp_color_picker_cb_t)(ui_comp_color_picker_panel_t *p_panel,
                                           uint32_t rgb, void *p_ctx);

typedef struct {
    uint32_t rgb;       /* 0xRRGGBB */
    int32_t width;      /* 0 -> 240 */
    ui_comp_color_picker_cb_t cb;
    void *p_ctx;
} ui_comp_color_picker_panel_cfg_t;

struct ui_comp_color_picker_panel_s {
    lv_obj_t *p_root;
    lv_obj_t *p_preview;
    lv_obj_t *p_value;
    ui_comp_slider_t r;
    ui_comp_slider_t g;
    ui_comp_slider_t b;
    uint32_t rgb;
    ui_comp_color_picker_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_color_picker_panel_init(ui_comp_color_picker_panel_t *p_panel,
                                      lv_obj_t *p_parent,
                                      const ui_comp_color_picker_panel_cfg_t *p_cfg);
void ui_comp_color_picker_panel_destroy(ui_comp_color_picker_panel_t *p_panel);
void ui_comp_color_picker_panel_set_color(ui_comp_color_picker_panel_t *p_panel,
                                          uint32_t rgb);
uint32_t ui_comp_color_picker_panel_get_color(
    const ui_comp_color_picker_panel_t *p_panel);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_COLOR_PICKER_PANEL_H */
