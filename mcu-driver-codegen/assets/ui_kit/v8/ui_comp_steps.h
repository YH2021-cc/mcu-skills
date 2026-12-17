/**
 * @file    ui_comp_steps.h
 * @brief   LVGL v8 步骤条
 */
#ifndef UI_COMP_STEPS_H
#define UI_COMP_STEPS_H

#include <stdint.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

#define UI_COMP_STEPS_MAX_ITEMS 8U

typedef struct ui_comp_steps_s ui_comp_steps_t;
typedef void (*ui_comp_steps_cb_t)(ui_comp_steps_t *p_steps, uint32_t index,
                                    void *p_ctx);

typedef struct {
    const char *const *pp_items;
    uint32_t count;
    uint32_t active;
    ui_comp_steps_cb_t cb;
    void *p_ctx;
} ui_comp_steps_cfg_t;

struct ui_comp_steps_s {
    lv_obj_t *p_root;
    lv_obj_t *p_items[UI_COMP_STEPS_MAX_ITEMS];
    uint32_t count;
    uint32_t active;
    ui_comp_steps_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_steps_init(ui_comp_steps_t *p_steps, lv_obj_t *p_parent,
                         const ui_comp_steps_cfg_t *p_cfg);
void ui_comp_steps_destroy(ui_comp_steps_t *p_steps);
void ui_comp_steps_set_active(ui_comp_steps_t *p_steps, uint32_t index);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_STEPS_H */
