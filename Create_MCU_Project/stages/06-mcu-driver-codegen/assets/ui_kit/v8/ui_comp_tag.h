/**
 * @file    ui_comp_tag.h
 * @brief   LVGL v8 标签
 */
#ifndef UI_COMP_TAG_H
#define UI_COMP_TAG_H

#include <stdbool.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    UI_COMP_TAG_NEUTRAL = 0,
    UI_COMP_TAG_INFO,
    UI_COMP_TAG_WARNING,
    UI_COMP_TAG_DANGER
} ui_comp_tag_severity_t;

typedef struct ui_comp_tag_s ui_comp_tag_t;
typedef void (*ui_comp_tag_close_cb_t)(ui_comp_tag_t *p_tag, void *p_ctx);

typedef struct {
    const char *p_text;
    ui_comp_tag_severity_t severity;
    bool closable;
    ui_comp_tag_close_cb_t cb;
    void *p_ctx;
} ui_comp_tag_cfg_t;

struct ui_comp_tag_s {
    lv_obj_t *p_root;
    lv_obj_t *p_label;
    lv_obj_t *p_close;
    ui_comp_tag_close_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_tag_init(ui_comp_tag_t *p_tag, lv_obj_t *p_parent,
                       const ui_comp_tag_cfg_t *p_cfg);
void ui_comp_tag_destroy(ui_comp_tag_t *p_tag);
void ui_comp_tag_set_text(ui_comp_tag_t *p_tag, const char *p_text);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_TAG_H */
