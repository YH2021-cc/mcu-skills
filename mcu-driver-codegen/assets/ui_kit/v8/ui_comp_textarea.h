/**
 * @file    ui_comp_textarea.h
 * @brief   LVGL v8 文本输入组件（lv_textarea）
 */
#ifndef UI_COMP_TEXTAREA_H
#define UI_COMP_TEXTAREA_H

#include <stdbool.h>
#include <stdint.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_textarea_s ui_comp_textarea_t;
typedef void (*ui_comp_textarea_cb_t)(ui_comp_textarea_t *p_textarea, void *p_ctx);

typedef struct {
    const char *p_text;
    const char *p_placeholder;
    bool one_line;
    bool password;
    uint32_t max_length;    /* 0 = 不限制 */
    int32_t width;          /* 0 -> 160 */
    int32_t height;         /* 0 -> 44 */
    ui_comp_textarea_cb_t cb;
    void *p_ctx;
} ui_comp_textarea_cfg_t;

struct ui_comp_textarea_s {
    lv_obj_t *p_root;
    ui_comp_textarea_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_textarea_init(ui_comp_textarea_t *p_textarea, lv_obj_t *p_parent,
                            const ui_comp_textarea_cfg_t *p_cfg);
void ui_comp_textarea_destroy(ui_comp_textarea_t *p_textarea);
void ui_comp_textarea_set_text(ui_comp_textarea_t *p_textarea, const char *p_text);
const char *ui_comp_textarea_get_text(const ui_comp_textarea_t *p_textarea);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_TEXTAREA_H */
