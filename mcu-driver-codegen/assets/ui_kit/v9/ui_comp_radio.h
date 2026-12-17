/**
 * @file    ui_comp_radio.h
 * @brief   LVGL v8 单选框
 */
#ifndef UI_COMP_RADIO_H
#define UI_COMP_RADIO_H

#include <stdbool.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_radio_s ui_comp_radio_t;
typedef void (*ui_comp_radio_cb_t)(ui_comp_radio_t *p_radio, void *p_ctx);

typedef struct {
    const char *p_text;
    bool checked;
    ui_comp_radio_cb_t cb;
    void *p_ctx;
} ui_comp_radio_cfg_t;

struct ui_comp_radio_s {
    lv_obj_t *p_root;
    ui_comp_radio_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_radio_init(ui_comp_radio_t *p_radio, lv_obj_t *p_parent,
                         const ui_comp_radio_cfg_t *p_cfg);
void ui_comp_radio_destroy(ui_comp_radio_t *p_radio);
void ui_comp_radio_set_checked(ui_comp_radio_t *p_radio, bool checked);
bool ui_comp_radio_get_checked(const ui_comp_radio_t *p_radio);
void ui_comp_radio_set_text(ui_comp_radio_t *p_radio, const char *p_text);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_RADIO_H */
