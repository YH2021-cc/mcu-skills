/**
 * @file    ui_comp_banner.h
 * @brief   LVGL v8 提示横幅组件
 */
#ifndef UI_COMP_BANNER_H
#define UI_COMP_BANNER_H

#include "lvgl.h"
#include "err.h"
#include "ui_comp_button.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    UI_COMP_BANNER_NEUTRAL = 0,
    UI_COMP_BANNER_INFO,
    UI_COMP_BANNER_WARNING,
    UI_COMP_BANNER_DANGER
} ui_comp_banner_severity_t;

typedef struct ui_comp_banner_s ui_comp_banner_t;
typedef void (*ui_comp_banner_cb_t)(ui_comp_banner_t *p_banner, void *p_ctx);

typedef struct {
    const char *p_text;
    const char *p_action_text;  /* NULL -> 无操作按钮 */
    ui_comp_banner_severity_t severity;
    int32_t height;             /* 0 -> 48 */
    ui_comp_banner_cb_t cb;
    void *p_ctx;
} ui_comp_banner_cfg_t;

struct ui_comp_banner_s {
    lv_obj_t *p_root;
    lv_obj_t *p_label;
    ui_comp_button_t action;
    ui_comp_banner_severity_t severity;
    ui_comp_banner_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_banner_init(ui_comp_banner_t *p_banner, lv_obj_t *p_parent,
                          const ui_comp_banner_cfg_t *p_cfg);
void ui_comp_banner_destroy(ui_comp_banner_t *p_banner);
void ui_comp_banner_set_text(ui_comp_banner_t *p_banner, const char *p_text);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_BANNER_H */
