/**
 * @file    ui_comp_navbar.h
 * @brief   LVGL v9 导航栏组件（返回 + 标题 + 可选动作）
 */
#ifndef UI_COMP_NAVBAR_H
#define UI_COMP_NAVBAR_H

#include "lvgl.h"
#include "err.h"
#include "ui_comp_button.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_navbar_s ui_comp_navbar_t;
typedef void (*ui_comp_navbar_cb_t)(ui_comp_navbar_t *p_navbar, void *p_ctx);

typedef struct {
    const char *p_title;
    const char *p_back_text;    /* NULL -> "<" */
    const char *p_action_text;  /* NULL -> 无右侧按钮 */
    ui_comp_navbar_cb_t back_cb;
    ui_comp_navbar_cb_t action_cb;
    void *p_ctx;
} ui_comp_navbar_cfg_t;

struct ui_comp_navbar_s {
    lv_obj_t *p_root;
    lv_obj_t *p_title;
    ui_comp_button_t back;
    ui_comp_button_t action;
    ui_comp_navbar_cb_t back_cb;
    ui_comp_navbar_cb_t action_cb;
    void *p_ctx;
};

err_t ui_comp_navbar_init(ui_comp_navbar_t *p_navbar, lv_obj_t *p_parent,
                          const ui_comp_navbar_cfg_t *p_cfg);
void ui_comp_navbar_destroy(ui_comp_navbar_t *p_navbar);
void ui_comp_navbar_set_title(ui_comp_navbar_t *p_navbar, const char *p_title);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_NAVBAR_H */
