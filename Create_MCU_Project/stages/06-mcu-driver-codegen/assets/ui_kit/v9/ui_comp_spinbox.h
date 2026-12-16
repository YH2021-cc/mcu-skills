/**
 * @file    ui_comp_spinbox.h
 * @brief   LVGL v9 数值输入组件（lv_spinbox）
 */
#ifndef UI_COMP_SPINBOX_H
#define UI_COMP_SPINBOX_H

#include <stdint.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_spinbox_s ui_comp_spinbox_t;
typedef void (*ui_comp_spinbox_cb_t)(ui_comp_spinbox_t *p_spinbox, void *p_ctx);

typedef struct {
    int32_t min;
    int32_t max;
    int32_t value;
    uint32_t step;
    uint8_t digits;         /* 0 -> 3 */
    uint8_t separator;      /* 0 -> 无分隔符 */
    int32_t width;          /* 0 -> 120 */
    int32_t height;         /* 0 -> 44 */
    ui_comp_spinbox_cb_t cb;
    void *p_ctx;
} ui_comp_spinbox_cfg_t;

struct ui_comp_spinbox_s {
    lv_obj_t *p_root;
    ui_comp_spinbox_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_spinbox_init(ui_comp_spinbox_t *p_spinbox, lv_obj_t *p_parent,
                           const ui_comp_spinbox_cfg_t *p_cfg);
void ui_comp_spinbox_destroy(ui_comp_spinbox_t *p_spinbox);
void ui_comp_spinbox_set_value(ui_comp_spinbox_t *p_spinbox, int32_t value);
int32_t ui_comp_spinbox_get_value(const ui_comp_spinbox_t *p_spinbox);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_SPINBOX_H */
