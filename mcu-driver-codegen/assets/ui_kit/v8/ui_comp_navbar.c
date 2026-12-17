/**
 * @file    ui_comp_navbar.c
 * @brief   LVGL v8 导航栏组件（返回 + 标题 + 可选动作）
 */
#include "ui_comp_navbar.h"
#include "ui_theme.h"

static void ui_comp_navbar_back_cb(ui_comp_button_t *p_button, void *p_ctx)
{
    ui_comp_navbar_t *p_navbar;

    (void)p_button;
    p_navbar = (ui_comp_navbar_t *)p_ctx;
    if (p_navbar != NULL && p_navbar->back_cb != NULL) {
        p_navbar->back_cb(p_navbar, p_navbar->p_ctx);
    }
}

static void ui_comp_navbar_action_cb(ui_comp_button_t *p_button, void *p_ctx)
{
    ui_comp_navbar_t *p_navbar;

    (void)p_button;
    p_navbar = (ui_comp_navbar_t *)p_ctx;
    if (p_navbar != NULL && p_navbar->action_cb != NULL) {
        p_navbar->action_cb(p_navbar, p_navbar->p_ctx);
    }
}

err_t ui_comp_navbar_init(ui_comp_navbar_t *p_navbar, lv_obj_t *p_parent,
                          const ui_comp_navbar_cfg_t *p_cfg)
{
    ui_comp_button_cfg_t button_cfg;

    if (p_navbar == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }

    p_navbar->p_root = lv_obj_create(p_parent);
    if (p_navbar->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_navbar->back_cb = p_cfg->back_cb;
    p_navbar->action_cb = p_cfg->action_cb;
    p_navbar->p_ctx = p_cfg->p_ctx;
    p_navbar->back.p_root = NULL;
    p_navbar->action.p_root = NULL;

    lv_obj_remove_style_all(p_navbar->p_root);
    lv_obj_add_style(p_navbar->p_root, ui_theme_style(UI_STYLE_BAR),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_navbar->p_root, lv_pct(100), 44);
    lv_obj_set_flex_flow(p_navbar->p_root, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(p_navbar->p_root, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(p_navbar->p_root, 8, 0);
    lv_obj_clear_flag(p_navbar->p_root, LV_OBJ_FLAG_SCROLLABLE);

    button_cfg.p_text = (p_cfg->p_back_text == NULL) ? "<" : p_cfg->p_back_text;
    button_cfg.variant = UI_COMP_BUTTON_SECONDARY;
    button_cfg.width = 44;
    button_cfg.height = 36;
    button_cfg.cb = ui_comp_navbar_back_cb;
    button_cfg.p_ctx = p_navbar;
    if (ui_comp_button_init(&p_navbar->back, p_navbar->p_root, &button_cfg) != ERR_OK) {
        lv_obj_del(p_navbar->p_root);
        p_navbar->p_root = NULL;
        return ERR_NO_MEM;
    }

    p_navbar->p_title = lv_label_create(p_navbar->p_root);
    if (p_navbar->p_title == NULL) {
        lv_obj_del(p_navbar->p_root);
        p_navbar->p_root = NULL;
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_navbar->p_title);
    lv_obj_add_style(p_navbar->p_title, ui_theme_style(UI_STYLE_LABEL_BODY),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_navbar->p_title, (p_cfg->p_title == NULL) ? "" : p_cfg->p_title);
    lv_obj_set_flex_grow(p_navbar->p_title, 1);
    lv_obj_set_style_text_align(p_navbar->p_title, LV_TEXT_ALIGN_CENTER, 0);

    if (p_cfg->p_action_text != NULL) {
        button_cfg.p_text = p_cfg->p_action_text;
        button_cfg.width = 0;
        button_cfg.cb = ui_comp_navbar_action_cb;
        button_cfg.p_ctx = p_navbar;
        if (ui_comp_button_init(&p_navbar->action, p_navbar->p_root, &button_cfg) != ERR_OK) {
            lv_obj_del(p_navbar->p_root);
            p_navbar->p_root = NULL;
            p_navbar->p_title = NULL;
            return ERR_NO_MEM;
        }
    }
    return ERR_OK;
}

void ui_comp_navbar_destroy(ui_comp_navbar_t *p_navbar)
{
    if (p_navbar == NULL) {
        return;
    }
    if (p_navbar->p_root != NULL) {
        lv_obj_del(p_navbar->p_root);
        p_navbar->p_root = NULL;
    }
    p_navbar->p_title = NULL;
    p_navbar->back.p_root = NULL;
    p_navbar->back.p_label = NULL;
    p_navbar->action.p_root = NULL;
    p_navbar->action.p_label = NULL;
    p_navbar->back_cb = NULL;
    p_navbar->action_cb = NULL;
    p_navbar->p_ctx = NULL;
}

void ui_comp_navbar_set_title(ui_comp_navbar_t *p_navbar, const char *p_title)
{
    if (p_navbar == NULL || p_navbar->p_title == NULL) {
        return;
    }
    lv_label_set_text(p_navbar->p_title, (p_title == NULL) ? "" : p_title);
}
