/**
 * @file    ui_comp_drawer.h
 * @brief   LVGL v8 侧边抽屉
 */
#ifndef UI_COMP_DRAWER_H
#define UI_COMP_DRAWER_H

#include <stdbool.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    UI_COMP_DRAWER_LEFT = 0,
    UI_COMP_DRAWER_RIGHT
} ui_comp_drawer_side_t;

typedef struct ui_comp_drawer_s ui_comp_drawer_t;

typedef struct {
    const char *p_title;
    const char *p_text;
    int32_t width;      /* 0 -> 260 */
    ui_comp_drawer_side_t side;
} ui_comp_drawer_cfg_t;

struct ui_comp_drawer_s {
    lv_obj_t *p_root;
    lv_obj_t *p_panel;
    lv_obj_t *p_title;
    lv_obj_t *p_text;
    lv_obj_t *p_body;
    bool visible;
};

err_t ui_comp_drawer_init(ui_comp_drawer_t *p_drawer, lv_obj_t *p_parent,
                          const ui_comp_drawer_cfg_t *p_cfg);
void ui_comp_drawer_destroy(ui_comp_drawer_t *p_drawer);
void ui_comp_drawer_show(ui_comp_drawer_t *p_drawer);
void ui_comp_drawer_hide(ui_comp_drawer_t *p_drawer);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_DRAWER_H */
