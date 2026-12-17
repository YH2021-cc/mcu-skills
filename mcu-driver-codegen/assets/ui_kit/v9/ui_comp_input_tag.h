/**
 * @file    ui_comp_input_tag.h
 * @brief   LVGL v8 标签输入
 */
#ifndef UI_COMP_INPUT_TAG_H
#define UI_COMP_INPUT_TAG_H

#include <stdint.h>
#include "lvgl.h"
#include "err.h"
#include "ui_comp_button.h"
#include "ui_comp_tag.h"
#include "ui_comp_textarea.h"

#ifdef __cplusplus
extern "C" {
#endif

#define UI_COMP_INPUT_TAG_MAX_TAGS 8U

typedef struct ui_comp_input_tag_s ui_comp_input_tag_t;
typedef void (*ui_comp_input_tag_cb_t)(ui_comp_input_tag_t *p_input_tag,
                                        const char *p_text, void *p_ctx);

typedef struct {
    const char *const *pp_tags;
    uint32_t count;
    ui_comp_input_tag_cb_t cb;
    void *p_ctx;
} ui_comp_input_tag_cfg_t;

struct ui_comp_input_tag_s {
    lv_obj_t *p_root;
    lv_obj_t *p_tags;
    ui_comp_textarea_t input;
    ui_comp_button_t add;
    ui_comp_tag_t tags[UI_COMP_INPUT_TAG_MAX_TAGS];
    uint32_t tag_count;
    ui_comp_input_tag_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_input_tag_init(ui_comp_input_tag_t *p_input_tag, lv_obj_t *p_parent,
                             const ui_comp_input_tag_cfg_t *p_cfg);
void ui_comp_input_tag_destroy(ui_comp_input_tag_t *p_input_tag);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_INPUT_TAG_H */
