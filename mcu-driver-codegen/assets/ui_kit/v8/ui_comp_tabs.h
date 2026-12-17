/**
 * @file    ui_comp_tabs.h
 * @brief   LVGL v8 标签页
 */
#ifndef UI_COMP_TABS_H
#define UI_COMP_TABS_H

#include <stdint.h>
#include "lvgl.h"
#include "err.h"
#include "ui_comp_segmented.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_tabs_s ui_comp_tabs_t;
typedef void (*ui_comp_tabs_cb_t)(ui_comp_tabs_t *p_tabs, uint32_t index,
                                    void *p_ctx);

typedef struct {
    const char *const *pp_labels;
    uint32_t count;
    uint32_t selected;
    int32_t width;      /* 0 -> 296 */
    ui_comp_tabs_cb_t cb;
    void *p_ctx;
} ui_comp_tabs_cfg_t;

struct ui_comp_tabs_s {
    lv_obj_t *p_root;
    lv_obj_t *p_body;
    ui_comp_segmented_t header;
    uint32_t selected;
    ui_comp_tabs_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_tabs_init(ui_comp_tabs_t *p_tabs, lv_obj_t *p_parent,
                        const ui_comp_tabs_cfg_t *p_cfg);
void ui_comp_tabs_destroy(ui_comp_tabs_t *p_tabs);
void ui_comp_tabs_set_selected(ui_comp_tabs_t *p_tabs, uint32_t selected);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_TABS_H */
