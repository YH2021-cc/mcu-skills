/**
 * @file    ui_comp_text.h
 * @brief   LVGL v8 文本组件
 */
#ifndef UI_COMP_TEXT_H
#define UI_COMP_TEXT_H

#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    UI_COMP_TEXT_DEFAULT = 0,
    UI_COMP_TEXT_MUTED,
    UI_COMP_TEXT_PRIMARY,
    UI_COMP_TEXT_WARNING,
    UI_COMP_TEXT_DANGER,
    UI_COMP_TEXT_DISABLED
} ui_comp_text_variant_t;

typedef struct ui_comp_text_s ui_comp_text_t;

typedef struct {
    const char *p_text;
    ui_comp_text_variant_t variant;
} ui_comp_text_cfg_t;

struct ui_comp_text_s {
    lv_obj_t *p_root;
    ui_comp_text_variant_t variant;
};

err_t ui_comp_text_init(ui_comp_text_t *p_text, lv_obj_t *p_parent,
                        const ui_comp_text_cfg_t *p_cfg);
void ui_comp_text_destroy(ui_comp_text_t *p_text);
void ui_comp_text_set_text(ui_comp_text_t *p_text, const char *p_text_value);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_TEXT_H */
