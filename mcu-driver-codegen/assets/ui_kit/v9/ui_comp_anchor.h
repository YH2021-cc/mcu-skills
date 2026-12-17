/**
 * @file    ui_comp_anchor.h
 * @brief   LVGL v8 锚点
 */
#ifndef UI_COMP_ANCHOR_H
#define UI_COMP_ANCHOR_H

#include <stdint.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

#define UI_COMP_ANCHOR_MAX_ITEMS 8U

typedef struct ui_comp_anchor_s ui_comp_anchor_t;
typedef void (*ui_comp_anchor_cb_t)(ui_comp_anchor_t *p_anchor, uint32_t index,
                                     void *p_ctx);

typedef struct {
    const char *const *pp_items;
    uint32_t count;
    ui_comp_anchor_cb_t cb;
    void *p_ctx;
} ui_comp_anchor_cfg_t;

struct ui_comp_anchor_s {
    lv_obj_t *p_root;
    lv_obj_t *p_items[UI_COMP_ANCHOR_MAX_ITEMS];
    uint32_t count;
    ui_comp_anchor_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_anchor_init(ui_comp_anchor_t *p_anchor, lv_obj_t *p_parent,
                          const ui_comp_anchor_cfg_t *p_cfg);
void ui_comp_anchor_destroy(ui_comp_anchor_t *p_anchor);
void ui_comp_anchor_set_index(ui_comp_anchor_t *p_anchor, uint32_t index);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_ANCHOR_H */
