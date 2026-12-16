/**
 * @file    ui_comp_button.h
 * @brief   LVGL v8 按钮组件
 * @details 支持 primary/secondary/danger 三种语义、pressed/disabled/focus 状态。
 */
#ifndef UI_COMP_BUTTON_H
#define UI_COMP_BUTTON_H

#include <stdbool.h>
#include <stdint.h>
#include "lvgl.h"
#include "err.h"
#include "ui_theme.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    UI_COMP_BUTTON_PRIMARY = 0,
    UI_COMP_BUTTON_SECONDARY,
    UI_COMP_BUTTON_DANGER
} ui_comp_button_variant_t;

typedef struct ui_comp_button_s ui_comp_button_t;

typedef void (*ui_comp_button_cb_t)(ui_comp_button_t *p_button, void *p_ctx);

typedef struct {
    const char *p_text;
    ui_comp_button_variant_t variant;
    int32_t width;          /* 0 = 内容自适应 */
    int32_t height;         /* 0 = 默认 44 */
    ui_comp_button_cb_t cb;
    void *p_ctx;
} ui_comp_button_cfg_t;

struct ui_comp_button_s {
    lv_obj_t *p_root;
    lv_obj_t *p_label;
    ui_comp_button_variant_t variant;
    ui_comp_button_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_button_init(ui_comp_button_t *p_button, lv_obj_t *p_parent,
                          const ui_comp_button_cfg_t *p_cfg);
void ui_comp_button_destroy(ui_comp_button_t *p_button);
void ui_comp_button_set_text(ui_comp_button_t *p_button, const char *p_text);
void ui_comp_button_set_enabled(ui_comp_button_t *p_button, bool enabled);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_BUTTON_H */
