/**
 * @file    ui_comp_list.h
 * @brief   LVGL v9 列表组件（flex 列 + 按钮；v9.6 lv_list 已弃用）
 */
#ifndef UI_COMP_LIST_H
#define UI_COMP_LIST_H

#include <stdint.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

#define UI_COMP_LIST_MAX_ITEMS 12U

typedef struct ui_comp_list_s ui_comp_list_t;

typedef struct {
    lv_obj_t *p_button;
    ui_comp_list_t *p_list;
    uint32_t index;
} ui_comp_list_item_t;

typedef void (*ui_comp_list_cb_t)(ui_comp_list_t *p_list, uint32_t index, void *p_ctx);

struct ui_comp_list_s {
    lv_obj_t *p_root;
    ui_comp_list_item_t items[UI_COMP_LIST_MAX_ITEMS];
    uint32_t item_count;
    ui_comp_list_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_list_init(ui_comp_list_t *p_list, lv_obj_t *p_parent,
                        int32_t width, int32_t height,
                        ui_comp_list_cb_t cb, void *p_ctx);
void ui_comp_list_destroy(ui_comp_list_t *p_list);
err_t ui_comp_list_add_text(ui_comp_list_t *p_list, const char *p_text);
err_t ui_comp_list_add_item(ui_comp_list_t *p_list, const char *p_text);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_LIST_H */
