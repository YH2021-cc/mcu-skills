/**
 * @file    ui_comp_banner.c
 * @brief   LVGL v8 提示横幅组件
 */
#include "ui_comp_banner.h"
#include "ui_theme.h"

static ui_style_id_t ui_comp_banner_style(ui_comp_banner_severity_t severity)
{
    if (severity == UI_COMP_BANNER_INFO) {
        return UI_STYLE_BANNER_INFO;
    }
    if (severity == UI_COMP_BANNER_WARNING) {
        return UI_STYLE_BANNER_WARNING;
    }
    if (severity == UI_COMP_BANNER_DANGER) {
        return UI_STYLE_BANNER_DANGER;
    }
    return UI_STYLE_BANNER_NEUTRAL;
}

static void ui_comp_banner_action_cb(ui_comp_button_t *p_button, void *p_ctx)
{
    ui_comp_banner_t *p_banner;

    (void)p_button;
    p_banner = (ui_comp_banner_t *)p_ctx;
    if (p_banner != NULL && p_banner->cb != NULL) {
        p_banner->cb(p_banner, p_banner->p_ctx);
    }
}

err_t ui_comp_banner_init(ui_comp_banner_t *p_banner, lv_obj_t *p_parent,
                          const ui_comp_banner_cfg_t *p_cfg)
{
    ui_comp_button_cfg_t button_cfg;

    if (p_banner == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }

    p_banner->p_root = lv_obj_create(p_parent);
    if (p_banner->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_banner->action.p_root = NULL;
    p_banner->severity = p_cfg->severity;
    p_banner->cb = p_cfg->cb;
    p_banner->p_ctx = p_cfg->p_ctx;

    lv_obj_remove_style_all(p_banner->p_root);
    lv_obj_add_style(p_banner->p_root, ui_theme_style(ui_comp_banner_style(p_cfg->severity)),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_banner->p_root, lv_pct(100),
                    (p_cfg->height == 0) ? 48 : p_cfg->height);
    lv_obj_set_flex_flow(p_banner->p_root, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(p_banner->p_root, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(p_banner->p_root, 8, 0);
    lv_obj_clear_flag(p_banner->p_root, LV_OBJ_FLAG_SCROLLABLE);

    p_banner->p_label = lv_label_create(p_banner->p_root);
    if (p_banner->p_label == NULL) {
        lv_obj_del(p_banner->p_root);
        p_banner->p_root = NULL;
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_banner->p_label);
    lv_obj_add_style(p_banner->p_label, ui_theme_style(UI_STYLE_LABEL_BODY),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_banner->p_label, (p_cfg->p_text == NULL) ? "" : p_cfg->p_text);
    lv_label_set_long_mode(p_banner->p_label, LV_LABEL_LONG_DOT);
    lv_obj_set_flex_grow(p_banner->p_label, 1);

    if (p_cfg->p_action_text != NULL) {
        button_cfg.p_text = p_cfg->p_action_text;
        button_cfg.variant = UI_COMP_BUTTON_SECONDARY;
        button_cfg.width = 84;
        button_cfg.height = 32;
        button_cfg.cb = ui_comp_banner_action_cb;
        button_cfg.p_ctx = p_banner;
        if (ui_comp_button_init(&p_banner->action, p_banner->p_root, &button_cfg) != ERR_OK) {
            lv_obj_del(p_banner->p_root);
            p_banner->p_root = NULL;
            p_banner->p_label = NULL;
            return ERR_NO_MEM;
        }
    }
    return ERR_OK;
}

void ui_comp_banner_destroy(ui_comp_banner_t *p_banner)
{
    if (p_banner == NULL) {
        return;
    }
    if (p_banner->p_root != NULL) {
        lv_obj_del(p_banner->p_root);
        p_banner->p_root = NULL;
    }
    p_banner->p_label = NULL;
    p_banner->action.p_root = NULL;
    p_banner->action.p_label = NULL;
    p_banner->cb = NULL;
    p_banner->p_ctx = NULL;
}

void ui_comp_banner_set_text(ui_comp_banner_t *p_banner, const char *p_text)
{
    if (p_banner == NULL || p_banner->p_label == NULL) {
        return;
    }
    lv_label_set_text(p_banner->p_label, (p_text == NULL) ? "" : p_text);
}
