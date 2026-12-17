/**
 * @file    ui_comp_backtop.c
 * @brief   LVGL v8 回到顶部按钮
 */
#include "ui_comp_backtop.h"
#include "ui_theme.h"

static void ui_comp_backtop_button_cb(ui_comp_button_t *p_button, void *p_ctx)
{
    ui_comp_backtop_t *p_backtop;

    (void)p_button;
    p_backtop = (ui_comp_backtop_t *)p_ctx;
    if (p_backtop != NULL && p_backtop->cb != NULL) {
        p_backtop->cb(p_backtop, p_backtop->p_ctx);
    }
}

err_t ui_comp_backtop_init(ui_comp_backtop_t *p_backtop, lv_obj_t *p_parent,
                           const ui_comp_backtop_cfg_t *p_cfg)
{
    ui_comp_button_cfg_t button_cfg;

    if (p_backtop == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_backtop->p_root = NULL;
    p_backtop->button.p_root = NULL;
    p_backtop->cb = p_cfg->cb;
    p_backtop->p_ctx = p_cfg->p_ctx;
    button_cfg.p_text = (p_cfg->p_text == NULL) ? "TOP" : p_cfg->p_text;
    button_cfg.variant = UI_COMP_BUTTON_SECONDARY;
    button_cfg.width = 64;
    button_cfg.height = 40;
    button_cfg.cb = ui_comp_backtop_button_cb;
    button_cfg.p_ctx = p_backtop;
    if (ui_comp_button_init(&p_backtop->button, p_parent, &button_cfg) != ERR_OK) {
        return ERR_NO_MEM;
    }
    p_backtop->p_root = p_backtop->button.p_root;
    return ERR_OK;
}

void ui_comp_backtop_destroy(ui_comp_backtop_t *p_backtop)
{
    if (p_backtop == NULL) {
        return;
    }
    ui_comp_button_destroy(&p_backtop->button);
    p_backtop->p_root = NULL;
    p_backtop->cb = NULL;
    p_backtop->p_ctx = NULL;
}
