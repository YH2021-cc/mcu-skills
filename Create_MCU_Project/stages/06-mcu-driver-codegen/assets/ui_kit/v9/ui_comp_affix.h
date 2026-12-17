/**
 * @file    ui_comp_affix.h
 * @brief   LVGL v8 固钉
 */
#ifndef UI_COMP_AFFIX_H
#define UI_COMP_AFFIX_H

#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_affix_s ui_comp_affix_t;

typedef struct {
    int32_t width;      /* 0 -> 100% */
    int32_t height;     /* 0 -> 内容高度 */
    int32_t offset;     /* 顶部偏移 */
} ui_comp_affix_cfg_t;

struct ui_comp_affix_s {
    lv_obj_t *p_root;
    lv_obj_t *p_parent;
    int32_t offset;
};

err_t ui_comp_affix_init(ui_comp_affix_t *p_affix, lv_obj_t *p_parent,
                         const ui_comp_affix_cfg_t *p_cfg);
void ui_comp_affix_destroy(ui_comp_affix_t *p_affix);
void ui_comp_affix_set_offset(ui_comp_affix_t *p_affix, int32_t offset);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_AFFIX_H */
