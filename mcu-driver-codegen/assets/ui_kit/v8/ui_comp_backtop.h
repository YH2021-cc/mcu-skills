/**
 * @file    ui_comp_backtop.h
 * @brief   LVGL v8 回到顶部按钮
 */
#ifndef UI_COMP_BACKTOP_H
#define UI_COMP_BACKTOP_H

#include "lvgl.h"
#include "err.h"
#include "ui_comp_button.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_backtop_s ui_comp_backtop_t;
typedef void (*ui_comp_backtop_cb_t)(ui_comp_backtop_t *p_backtop, void *p_ctx);

typedef struct {
    const char *p_text;     /* NULL -> TOP */
    ui_comp_backtop_cb_t cb;
    void *p_ctx;
} ui_comp_backtop_cfg_t;

struct ui_comp_backtop_s {
    lv_obj_t *p_root;
    ui_comp_button_t button;
    ui_comp_backtop_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_backtop_init(ui_comp_backtop_t *p_backtop, lv_obj_t *p_parent,
                           const ui_comp_backtop_cfg_t *p_cfg);
void ui_comp_backtop_destroy(ui_comp_backtop_t *p_backtop);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_BACKTOP_H */
