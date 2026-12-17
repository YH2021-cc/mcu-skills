/**
 * @file    ui_comp_autocomplete.h
 * @brief   LVGL v8 自动补全输入
 */
#ifndef UI_COMP_AUTOCOMPLETE_H
#define UI_COMP_AUTOCOMPLETE_H

#include "lvgl.h"
#include "err.h"
#include "ui_comp_dropdown.h"
#include "ui_comp_textarea.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_autocomplete_s ui_comp_autocomplete_t;
typedef void (*ui_comp_autocomplete_cb_t)(ui_comp_autocomplete_t *p_autocomplete,
                                           const char *p_text, void *p_ctx);

typedef struct {
    const char *p_value;
    const char *p_candidates;   /* 以 '\n' 分隔 */
    int32_t width;              /* 0 -> 180 */
    ui_comp_autocomplete_cb_t cb;
    void *p_ctx;
} ui_comp_autocomplete_cfg_t;

struct ui_comp_autocomplete_s {
    lv_obj_t *p_root;
    ui_comp_textarea_t input;
    ui_comp_dropdown_t suggestions;
    const char *p_candidates;
    ui_comp_autocomplete_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_autocomplete_init(ui_comp_autocomplete_t *p_autocomplete,
                                lv_obj_t *p_parent,
                                const ui_comp_autocomplete_cfg_t *p_cfg);
void ui_comp_autocomplete_destroy(ui_comp_autocomplete_t *p_autocomplete);
void ui_comp_autocomplete_set_text(ui_comp_autocomplete_t *p_autocomplete,
                                   const char *p_text);
const char *ui_comp_autocomplete_get_text(
    const ui_comp_autocomplete_t *p_autocomplete);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_AUTOCOMPLETE_H */
