/**
 * @file    ui_comp_transfer.h
 * @brief   LVGL v8 穿梭框
 */
#ifndef UI_COMP_TRANSFER_H
#define UI_COMP_TRANSFER_H

#include <stdbool.h>
#include <stdint.h>
#include "lvgl.h"
#include "err.h"
#include "ui_comp_button.h"
#include "ui_comp_checkbox.h"

#ifdef __cplusplus
extern "C" {
#endif

#define UI_COMP_TRANSFER_MAX_ITEMS 12U

typedef struct ui_comp_transfer_s ui_comp_transfer_t;
typedef void (*ui_comp_transfer_cb_t)(ui_comp_transfer_t *p_transfer,
                                       uint32_t index, bool moved, void *p_ctx);

typedef struct {
    const char *const *pp_items;
    uint32_t count;
    ui_comp_transfer_cb_t cb;
    void *p_ctx;
} ui_comp_transfer_cfg_t;

struct ui_comp_transfer_s {
    lv_obj_t *p_root;
    lv_obj_t *p_left;
    lv_obj_t *p_right;
    lv_obj_t *p_buttons;
    ui_comp_button_t add;
    ui_comp_button_t remove;
    ui_comp_checkbox_t left[UI_COMP_TRANSFER_MAX_ITEMS];
    ui_comp_checkbox_t right[UI_COMP_TRANSFER_MAX_ITEMS];
    bool moved[UI_COMP_TRANSFER_MAX_ITEMS];
    uint32_t count;
    ui_comp_transfer_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_transfer_init(ui_comp_transfer_t *p_transfer, lv_obj_t *p_parent,
                            const ui_comp_transfer_cfg_t *p_cfg);
void ui_comp_transfer_destroy(ui_comp_transfer_t *p_transfer);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_TRANSFER_H */
