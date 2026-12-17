/**
 * @file    ui_comp_input_otp.h
 * @brief   LVGL v8 验证码输入
 */
#ifndef UI_COMP_INPUT_OTP_H
#define UI_COMP_INPUT_OTP_H

#include <stdint.h>
#include "lvgl.h"
#include "err.h"
#include "ui_comp_textarea.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_input_otp_s ui_comp_input_otp_t;
typedef void (*ui_comp_input_otp_cb_t)(ui_comp_input_otp_t *p_otp, void *p_ctx);

typedef struct {
    const char *p_value;
    uint32_t length;
    ui_comp_input_otp_cb_t cb;
    void *p_ctx;
} ui_comp_input_otp_cfg_t;

struct ui_comp_input_otp_s {
    lv_obj_t *p_root;
    ui_comp_textarea_t input;
    ui_comp_input_otp_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_input_otp_init(ui_comp_input_otp_t *p_otp, lv_obj_t *p_parent,
                             const ui_comp_input_otp_cfg_t *p_cfg);
void ui_comp_input_otp_destroy(ui_comp_input_otp_t *p_otp);
void ui_comp_input_otp_set_value(ui_comp_input_otp_t *p_otp, const char *p_value);
const char *ui_comp_input_otp_get_value(const ui_comp_input_otp_t *p_otp);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_INPUT_OTP_H */
