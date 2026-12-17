/**
 * @file    ui_comp_typography.h
 * @brief   LVGL v8 排版文本组件
 */
#ifndef UI_COMP_TYPOGRAPHY_H
#define UI_COMP_TYPOGRAPHY_H

#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    UI_COMP_TYPOGRAPHY_H1 = 0,
    UI_COMP_TYPOGRAPHY_H2,
    UI_COMP_TYPOGRAPHY_H3,
    UI_COMP_TYPOGRAPHY_BODY,
    UI_COMP_TYPOGRAPHY_SMALL
} ui_comp_typography_level_t;

typedef struct ui_comp_typography_s ui_comp_typography_t;

typedef struct {
    const char *p_text;
    ui_comp_typography_level_t level;
} ui_comp_typography_cfg_t;

struct ui_comp_typography_s {
    lv_obj_t *p_root;
    ui_comp_typography_level_t level;
};

err_t ui_comp_typography_init(ui_comp_typography_t *p_typography, lv_obj_t *p_parent,
                              const ui_comp_typography_cfg_t *p_cfg);
void ui_comp_typography_destroy(ui_comp_typography_t *p_typography);
void ui_comp_typography_set_text(ui_comp_typography_t *p_typography,
                                 const char *p_text_value);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_TYPOGRAPHY_H */
