/**
 * @file    ui_comp_descriptions.h
 * @brief   LVGL v8 描述列表
 */
#ifndef UI_COMP_DESCRIPTIONS_H
#define UI_COMP_DESCRIPTIONS_H

#include <stdint.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    const char *p_label;
    const char *p_value;
} ui_comp_description_item_t;

typedef struct ui_comp_descriptions_s ui_comp_descriptions_t;

typedef struct {
    const ui_comp_description_item_t *p_items;
    uint32_t count;
    uint32_t columns;   /* 1..4 */
} ui_comp_descriptions_cfg_t;

struct ui_comp_descriptions_s {
    lv_obj_t *p_root;
};

err_t ui_comp_descriptions_init(ui_comp_descriptions_t *p_descriptions,
                                lv_obj_t *p_parent,
                                const ui_comp_descriptions_cfg_t *p_cfg);
void ui_comp_descriptions_destroy(ui_comp_descriptions_t *p_descriptions);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_DESCRIPTIONS_H */
