/**
 * @file    ui_comp_menu.h
 * @brief   LVGL v8 菜单
 */
#ifndef UI_COMP_MENU_H
#define UI_COMP_MENU_H

#include <stdint.h>
#include "lvgl.h"
#include "err.h"
#include "ui_comp_list.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_menu_s ui_comp_menu_t;
typedef void (*ui_comp_menu_cb_t)(ui_comp_menu_t *p_menu, uint32_t index,
                                    void *p_ctx);

typedef struct {
    const char *const *pp_items;
    uint32_t count;
    int32_t width;      /* 0 -> 160 */
    int32_t height;     /* 0 -> 120 */
    ui_comp_menu_cb_t cb;
    void *p_ctx;
} ui_comp_menu_cfg_t;

struct ui_comp_menu_s {
    lv_obj_t *p_root;
    ui_comp_list_t list;
    ui_comp_menu_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_menu_init(ui_comp_menu_t *p_menu, lv_obj_t *p_parent,
                        const ui_comp_menu_cfg_t *p_cfg);
void ui_comp_menu_destroy(ui_comp_menu_t *p_menu);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_MENU_H */
