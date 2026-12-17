/**
 * @file    ui_comp_popconfirm.h
 * @brief   LVGL v8 气泡确认
 */
#ifndef UI_COMP_POPCONFIRM_H
#define UI_COMP_POPCONFIRM_H

#include <stdbool.h>
#include "lvgl.h"
#include "err.h"
#include "ui_comp_button.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_popconfirm_s ui_comp_popconfirm_t;
typedef void (*ui_comp_popconfirm_cb_t)(ui_comp_popconfirm_t *p_popconfirm,
                                         bool confirmed, void *p_ctx);

typedef struct {
    const char *p_text;
    const char *p_confirm_text;
    const char *p_cancel_text;
    int32_t width;      /* 0 -> 220 */
    ui_comp_popconfirm_cb_t cb;
    void *p_ctx;
} ui_comp_popconfirm_cfg_t;

struct ui_comp_popconfirm_s {
    lv_obj_t *p_root;
    lv_obj_t *p_label;
    ui_comp_button_t confirm;
    ui_comp_button_t cancel;
    ui_comp_popconfirm_cb_t cb;
    void *p_ctx;
    bool visible;
};

err_t ui_comp_popconfirm_init(ui_comp_popconfirm_t *p_popconfirm, lv_obj_t *p_parent,
                              const ui_comp_popconfirm_cfg_t *p_cfg);
void ui_comp_popconfirm_destroy(ui_comp_popconfirm_t *p_popconfirm);
void ui_comp_popconfirm_show(ui_comp_popconfirm_t *p_popconfirm);
void ui_comp_popconfirm_hide(ui_comp_popconfirm_t *p_popconfirm);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_POPCONFIRM_H */
