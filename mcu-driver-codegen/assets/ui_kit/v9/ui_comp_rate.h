/**
 * @file    ui_comp_rate.h
 * @brief   LVGL v8 星级评分
 */
#ifndef UI_COMP_RATE_H
#define UI_COMP_RATE_H

#include <stdint.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

#define UI_COMP_RATE_MAX 10U

typedef struct ui_comp_rate_s ui_comp_rate_t;
typedef void (*ui_comp_rate_cb_t)(ui_comp_rate_t *p_rate, int32_t value, void *p_ctx);

typedef struct {
    int32_t value;
    int32_t max;            /* 0 -> 5；最大 10 */
    ui_comp_rate_cb_t cb;
    void *p_ctx;
} ui_comp_rate_cfg_t;

struct ui_comp_rate_s {
    lv_obj_t *p_root;
    lv_obj_t *p_items[UI_COMP_RATE_MAX];
    int32_t value;
    int32_t max;
    ui_comp_rate_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_rate_init(ui_comp_rate_t *p_rate, lv_obj_t *p_parent,
                        const ui_comp_rate_cfg_t *p_cfg);
void ui_comp_rate_destroy(ui_comp_rate_t *p_rate);
void ui_comp_rate_set_value(ui_comp_rate_t *p_rate, int32_t value);
int32_t ui_comp_rate_get_value(const ui_comp_rate_t *p_rate);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_RATE_H */
