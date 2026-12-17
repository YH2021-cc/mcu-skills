/**
 * @file    ui_comp_watermark.h
 * @brief   LVGL v8 水印
 */
#ifndef UI_COMP_WATERMARK_H
#define UI_COMP_WATERMARK_H

#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_watermark_s ui_comp_watermark_t;

typedef struct {
    const char *p_text;
    int32_t rows;       /* 0 -> 4 */
    int32_t cols;       /* 0 -> 3 */
    int32_t width;      /* 0 -> 100% */
    int32_t height;     /* 0 -> 100% */
} ui_comp_watermark_cfg_t;

struct ui_comp_watermark_s {
    lv_obj_t *p_root;
};

err_t ui_comp_watermark_init(ui_comp_watermark_t *p_watermark, lv_obj_t *p_parent,
                             const ui_comp_watermark_cfg_t *p_cfg);
void ui_comp_watermark_destroy(ui_comp_watermark_t *p_watermark);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_WATERMARK_H */
