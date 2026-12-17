/**
 * @file    ui_comp_tour.h
 * @brief   LVGL v8 分步引导
 */
#ifndef UI_COMP_TOUR_H
#define UI_COMP_TOUR_H

#include <stdbool.h>
#include <stdint.h>
#include "lvgl.h"
#include "err.h"
#include "ui_comp_button.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_tour_s ui_comp_tour_t;
typedef void (*ui_comp_tour_cb_t)(ui_comp_tour_t *p_tour, uint32_t index,
                                    void *p_ctx);

typedef struct {
    const char *const *pp_steps;
    uint32_t count;
    ui_comp_tour_cb_t cb;
    void *p_ctx;
} ui_comp_tour_cfg_t;

struct ui_comp_tour_s {
    lv_obj_t *p_root;
    lv_obj_t *p_panel;
    lv_obj_t *p_label;
    ui_comp_button_t prev;
    ui_comp_button_t next;
    const char *const *pp_steps;
    uint32_t count;
    uint32_t index;
    bool visible;
    ui_comp_tour_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_tour_init(ui_comp_tour_t *p_tour, lv_obj_t *p_parent,
                        const ui_comp_tour_cfg_t *p_cfg);
void ui_comp_tour_destroy(ui_comp_tour_t *p_tour);
void ui_comp_tour_show(ui_comp_tour_t *p_tour);
void ui_comp_tour_hide(ui_comp_tour_t *p_tour);
void ui_comp_tour_set_step(ui_comp_tour_t *p_tour, uint32_t index);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_TOUR_H */
