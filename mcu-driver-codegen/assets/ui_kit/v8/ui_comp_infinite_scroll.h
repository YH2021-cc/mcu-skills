/**
 * @file    ui_comp_infinite_scroll.h
 * @brief   LVGL v8 无限滚动
 */
#ifndef UI_COMP_INFINITE_SCROLL_H
#define UI_COMP_INFINITE_SCROLL_H

#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_infinite_scroll_s ui_comp_infinite_scroll_t;
typedef void (*ui_comp_infinite_scroll_cb_t)(
    ui_comp_infinite_scroll_t *p_scroll, void *p_ctx);

typedef struct {
    int32_t width;      /* 0 -> 100% */
    int32_t height;     /* 0 -> 160 */
    ui_comp_infinite_scroll_cb_t cb;
    void *p_ctx;
} ui_comp_infinite_scroll_cfg_t;

struct ui_comp_infinite_scroll_s {
    lv_obj_t *p_root;
    ui_comp_infinite_scroll_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_infinite_scroll_init(ui_comp_infinite_scroll_t *p_scroll,
                                    lv_obj_t *p_parent,
                                    const ui_comp_infinite_scroll_cfg_t *p_cfg);
void ui_comp_infinite_scroll_destroy(ui_comp_infinite_scroll_t *p_scroll);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_INFINITE_SCROLL_H */
