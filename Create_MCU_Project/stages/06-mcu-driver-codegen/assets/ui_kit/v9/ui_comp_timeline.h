/**
 * @file    ui_comp_timeline.h
 * @brief   LVGL v8 时间线
 */
#ifndef UI_COMP_TIMELINE_H
#define UI_COMP_TIMELINE_H

#include <stdint.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    const char *p_time;
    const char *p_title;
    const char *p_text;
} ui_comp_timeline_item_t;

typedef struct ui_comp_timeline_s ui_comp_timeline_t;

typedef struct {
    const ui_comp_timeline_item_t *p_items;
    uint32_t count;
    int32_t gap;
} ui_comp_timeline_cfg_t;

struct ui_comp_timeline_s {
    lv_obj_t *p_root;
};

err_t ui_comp_timeline_init(ui_comp_timeline_t *p_timeline, lv_obj_t *p_parent,
                            const ui_comp_timeline_cfg_t *p_cfg);
void ui_comp_timeline_destroy(ui_comp_timeline_t *p_timeline);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_TIMELINE_H */
