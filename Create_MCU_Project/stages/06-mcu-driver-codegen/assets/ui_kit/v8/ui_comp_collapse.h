/**
 * @file    ui_comp_collapse.h
 * @brief   LVGL v8 折叠面板
 */
#ifndef UI_COMP_COLLAPSE_H
#define UI_COMP_COLLAPSE_H

#include <stdbool.h>
#include "lvgl.h"
#include "err.h"
#include "ui_comp_button.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_collapse_s ui_comp_collapse_t;
typedef void (*ui_comp_collapse_cb_t)(ui_comp_collapse_t *p_collapse,
                                       bool expanded, void *p_ctx);

typedef struct {
    const char *p_title;
    const char *p_text;
    bool expanded;
    ui_comp_collapse_cb_t cb;
    void *p_ctx;
} ui_comp_collapse_cfg_t;

struct ui_comp_collapse_s {
    lv_obj_t *p_root;
    lv_obj_t *p_body;
    ui_comp_button_t header;
    bool expanded;
    ui_comp_collapse_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_collapse_init(ui_comp_collapse_t *p_collapse, lv_obj_t *p_parent,
                            const ui_comp_collapse_cfg_t *p_cfg);
void ui_comp_collapse_destroy(ui_comp_collapse_t *p_collapse);
void ui_comp_collapse_set_expanded(ui_comp_collapse_t *p_collapse, bool expanded);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_COLLAPSE_H */
