/**
 * @file    ui_comp_pagination.h
 * @brief   LVGL v8 分页
 */
#ifndef UI_COMP_PAGINATION_H
#define UI_COMP_PAGINATION_H

#include <stdint.h>
#include "lvgl.h"
#include "err.h"
#include "ui_comp_button.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_pagination_s ui_comp_pagination_t;
typedef void (*ui_comp_pagination_cb_t)(ui_comp_pagination_t *p_pagination,
                                         uint32_t current, void *p_ctx);

typedef struct {
    uint32_t total_pages;
    uint32_t current;
    ui_comp_pagination_cb_t cb;
    void *p_ctx;
} ui_comp_pagination_cfg_t;

struct ui_comp_pagination_s {
    lv_obj_t *p_root;
    ui_comp_button_t prev;
    ui_comp_button_t next;
    lv_obj_t *p_label;
    uint32_t total_pages;
    uint32_t current;
    ui_comp_pagination_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_pagination_init(ui_comp_pagination_t *p_pagination, lv_obj_t *p_parent,
                              const ui_comp_pagination_cfg_t *p_cfg);
void ui_comp_pagination_destroy(ui_comp_pagination_t *p_pagination);
void ui_comp_pagination_set_current(ui_comp_pagination_t *p_pagination, uint32_t current);
uint32_t ui_comp_pagination_get_current(const ui_comp_pagination_t *p_pagination);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_PAGINATION_H */
