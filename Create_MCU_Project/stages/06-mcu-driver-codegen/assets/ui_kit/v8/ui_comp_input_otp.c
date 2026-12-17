/**
 * @file    ui_comp_input_otp.c
 * @brief   LVGL v8 验证码输入
 */
#include "ui_comp_input_otp.h"
#include "ui_theme.h"

static void ui_comp_input_otp_cb(ui_comp_textarea_t *p_textarea, void *p_ctx)
{
    ui_comp_input_otp_t *p_otp;

    (void)p_textarea;
    p_otp = (ui_comp_input_otp_t *)p_ctx;
    if (p_otp != NULL && p_otp->cb != NULL) {
        p_otp->cb(p_otp, p_otp->p_ctx);
    }
}

err_t ui_comp_input_otp_init(ui_comp_input_otp_t *p_otp, lv_obj_t *p_parent,
                             const ui_comp_input_otp_cfg_t *p_cfg)
{
    ui_comp_textarea_cfg_t textarea_cfg = {0};

    if (p_otp == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_otp->p_root = NULL;
    p_otp->input.p_root = NULL;
    p_otp->cb = p_cfg->cb;
    p_otp->p_ctx = p_cfg->p_ctx;
    textarea_cfg.p_text = p_cfg->p_value;
    textarea_cfg.p_placeholder = "000000";
    textarea_cfg.one_line = true;
    textarea_cfg.max_length = p_cfg->length;
    textarea_cfg.width = 180;
    textarea_cfg.height = 44;
    textarea_cfg.cb = ui_comp_input_otp_cb;
    textarea_cfg.p_ctx = p_otp;
    if (ui_comp_textarea_init(&p_otp->input, p_parent, &textarea_cfg) != ERR_OK) {
        return ERR_NO_MEM;
    }
    p_otp->p_root = p_otp->input.p_root;
    return ERR_OK;
}

void ui_comp_input_otp_destroy(ui_comp_input_otp_t *p_otp)
{
    if (p_otp == NULL) {
        return;
    }
    ui_comp_textarea_destroy(&p_otp->input);
    p_otp->p_root = NULL;
    p_otp->cb = NULL;
    p_otp->p_ctx = NULL;
}

void ui_comp_input_otp_set_value(ui_comp_input_otp_t *p_otp, const char *p_value)
{
    if (p_otp == NULL) {
        return;
    }
    ui_comp_textarea_set_text(&p_otp->input, p_value);
}

const char *ui_comp_input_otp_get_value(const ui_comp_input_otp_t *p_otp)
{
    if (p_otp == NULL) {
        return "";
    }
    return ui_comp_textarea_get_text(&p_otp->input);
}
