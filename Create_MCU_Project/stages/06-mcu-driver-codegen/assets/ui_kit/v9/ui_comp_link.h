/**
 * @file    ui_comp_link.h
 * @brief   LVGL v8 链接组件
 */
#ifndef UI_COMP_LINK_H
#define UI_COMP_LINK_H

#include <stdbool.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_link_s ui_comp_link_t;
typedef void (*ui_comp_link_cb_t)(ui_comp_link_t *p_link, void *p_ctx);

typedef struct {
    const char *p_text;
    bool disabled;
    ui_comp_link_cb_t cb;
    void *p_ctx;
} ui_comp_link_cfg_t;

struct ui_comp_link_s {
    lv_obj_t *p_root;
    bool disabled;
    ui_comp_link_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_link_init(ui_comp_link_t *p_link, lv_obj_t *p_parent,
                        const ui_comp_link_cfg_t *p_cfg);
void ui_comp_link_destroy(ui_comp_link_t *p_link);
void ui_comp_link_set_text(ui_comp_link_t *p_link, const char *p_text);
void ui_comp_link_set_disabled(ui_comp_link_t *p_link, bool disabled);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_LINK_H */
