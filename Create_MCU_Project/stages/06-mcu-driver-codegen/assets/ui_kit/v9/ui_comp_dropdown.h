/**
 * @file    ui_comp_dropdown.h
 * @brief   LVGL v9 下拉选择组件（lv_dropdown）
 */
#ifndef UI_COMP_DROPDOWN_H
#define UI_COMP_DROPDOWN_H

#include <stdint.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_dropdown_s ui_comp_dropdown_t;
typedef void (*ui_comp_dropdown_cb_t)(ui_comp_dropdown_t *p_dropdown, void *p_ctx);

typedef struct {
    const char *p_options;  /* 以 '\n' 分隔 */
    uint32_t selected;
    int32_t width;          /* 0 -> 160 */
    int32_t height;         /* 0 -> 44 */
    ui_comp_dropdown_cb_t cb;
    void *p_ctx;
} ui_comp_dropdown_cfg_t;

struct ui_comp_dropdown_s {
    lv_obj_t *p_root;
    ui_comp_dropdown_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_dropdown_init(ui_comp_dropdown_t *p_dropdown, lv_obj_t *p_parent,
                            const ui_comp_dropdown_cfg_t *p_cfg);
void ui_comp_dropdown_destroy(ui_comp_dropdown_t *p_dropdown);
void ui_comp_dropdown_set_selected(ui_comp_dropdown_t *p_dropdown, uint32_t selected);
uint32_t ui_comp_dropdown_get_selected(const ui_comp_dropdown_t *p_dropdown);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_DROPDOWN_H */
