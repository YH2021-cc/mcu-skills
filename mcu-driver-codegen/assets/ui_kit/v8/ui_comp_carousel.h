/**
 * @file    ui_comp_carousel.h
 * @brief   LVGL v8 文字走马灯
 */
#ifndef UI_COMP_CAROUSEL_H
#define UI_COMP_CAROUSEL_H

#include <stdint.h>
#include "lvgl.h"
#include "err.h"
#include "ui_comp_button.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_carousel_s ui_comp_carousel_t;
typedef void (*ui_comp_carousel_cb_t)(ui_comp_carousel_t *p_carousel,
                                       uint32_t index, void *p_ctx);

typedef struct {
    const char *const *pp_items;
    uint32_t count;
    uint32_t initial;
    int32_t width;      /* 0 -> 240 */
    ui_comp_carousel_cb_t cb;
    void *p_ctx;
} ui_comp_carousel_cfg_t;

struct ui_comp_carousel_s {
    lv_obj_t *p_root;
    lv_obj_t *p_label;
    lv_obj_t *p_buttons;
    ui_comp_button_t prev;
    ui_comp_button_t next;
    const char *const *pp_items;
    uint32_t count;
    uint32_t index;
    ui_comp_carousel_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_carousel_init(ui_comp_carousel_t *p_carousel, lv_obj_t *p_parent,
                            const ui_comp_carousel_cfg_t *p_cfg);
void ui_comp_carousel_destroy(ui_comp_carousel_t *p_carousel);
void ui_comp_carousel_set_index(ui_comp_carousel_t *p_carousel, uint32_t index);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_CAROUSEL_H */
