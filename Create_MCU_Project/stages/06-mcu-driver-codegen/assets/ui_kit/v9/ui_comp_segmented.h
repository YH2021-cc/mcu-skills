/**
 * @file    ui_comp_segmented.h
 * @brief   LVGL v9 分段选择组件
 */
#ifndef UI_COMP_SEGMENTED_H
#define UI_COMP_SEGMENTED_H

#include <stdint.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

#define UI_COMP_SEGMENTED_MAX_ITEMS 4U

typedef struct ui_comp_segmented_s ui_comp_segmented_t;

typedef struct {
    lv_obj_t *p_button;
    lv_obj_t *p_label;
    ui_comp_segmented_t *p_segmented;
    uint32_t index;
} ui_comp_segmented_item_t;

typedef void (*ui_comp_segmented_cb_t)(ui_comp_segmented_t *p_segmented,
                                       uint32_t index, void *p_ctx);

typedef struct {
    const char *const *pp_labels;
    uint32_t count;
    uint32_t selected;
    int32_t width;          /* 0 -> 160 */
    int32_t height;         /* 0 -> 40 */
    ui_comp_segmented_cb_t cb;
    void *p_ctx;
} ui_comp_segmented_cfg_t;

struct ui_comp_segmented_s {
    lv_obj_t *p_root;
    ui_comp_segmented_item_t items[UI_COMP_SEGMENTED_MAX_ITEMS];
    uint32_t count;
    uint32_t selected;
    ui_comp_segmented_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_segmented_init(ui_comp_segmented_t *p_segmented, lv_obj_t *p_parent,
                             const ui_comp_segmented_cfg_t *p_cfg);
void ui_comp_segmented_destroy(ui_comp_segmented_t *p_segmented);
void ui_comp_segmented_set_selected(ui_comp_segmented_t *p_segmented,
                                    uint32_t selected);
uint32_t ui_comp_segmented_get_selected(const ui_comp_segmented_t *p_segmented);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_SEGMENTED_H */
