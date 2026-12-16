/**
 * @file    ui_comp_roller.h
 * @brief   LVGL v9 滚轮选择组件（lv_roller）
 */
#ifndef UI_COMP_ROLLER_H
#define UI_COMP_ROLLER_H

#include <stdint.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_roller_s ui_comp_roller_t;
typedef void (*ui_comp_roller_cb_t)(ui_comp_roller_t *p_roller, void *p_ctx);

typedef struct {
    const char *p_options;  /* 以 '\n' 分隔 */
    uint16_t selected;
    uint16_t visible_rows;  /* 0 -> 3 */
    int32_t width;          /* 0 -> 120 */
    int32_t height;         /* 0 -> 80 */
    ui_comp_roller_cb_t cb;
    void *p_ctx;
} ui_comp_roller_cfg_t;

struct ui_comp_roller_s {
    lv_obj_t *p_root;
    ui_comp_roller_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_roller_init(ui_comp_roller_t *p_roller, lv_obj_t *p_parent,
                          const ui_comp_roller_cfg_t *p_cfg);
void ui_comp_roller_destroy(ui_comp_roller_t *p_roller);
void ui_comp_roller_set_selected(ui_comp_roller_t *p_roller, uint16_t selected);
uint16_t ui_comp_roller_get_selected(const ui_comp_roller_t *p_roller);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_ROLLER_H */
