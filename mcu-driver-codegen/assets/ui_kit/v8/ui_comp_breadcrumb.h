/**
 * @file    ui_comp_breadcrumb.h
 * @brief   LVGL v8 面包屑
 */
#ifndef UI_COMP_BREADCRUMB_H
#define UI_COMP_BREADCRUMB_H

#include <stdint.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

#define UI_COMP_BREADCRUMB_MAX_ITEMS 8U

typedef struct ui_comp_breadcrumb_s ui_comp_breadcrumb_t;
typedef void (*ui_comp_breadcrumb_cb_t)(ui_comp_breadcrumb_t *p_breadcrumb,
                                         uint32_t index, void *p_ctx);

typedef struct {
    const char *const *pp_items;
    uint32_t count;
    ui_comp_breadcrumb_cb_t cb;
    void *p_ctx;
} ui_comp_breadcrumb_cfg_t;

struct ui_comp_breadcrumb_s {
    lv_obj_t *p_root;
    lv_obj_t *p_items[UI_COMP_BREADCRUMB_MAX_ITEMS];
    uint32_t count;
    ui_comp_breadcrumb_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_breadcrumb_init(ui_comp_breadcrumb_t *p_breadcrumb, lv_obj_t *p_parent,
                              const ui_comp_breadcrumb_cfg_t *p_cfg);
void ui_comp_breadcrumb_destroy(ui_comp_breadcrumb_t *p_breadcrumb);
void ui_comp_breadcrumb_set_index(ui_comp_breadcrumb_t *p_breadcrumb, uint32_t index);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_BREADCRUMB_H */
