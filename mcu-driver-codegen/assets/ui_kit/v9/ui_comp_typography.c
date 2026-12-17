/**
 * @file    ui_comp_typography.c
 * @brief   LVGL v8 排版文本组件
 */
#include "ui_comp_typography.h"
#include "ui_theme.h"

static ui_style_id_t ui_comp_typography_style(ui_comp_typography_level_t level)
{
    switch (level) {
    case UI_COMP_TYPOGRAPHY_H1:
        return UI_STYLE_LABEL_LARGE;
    case UI_COMP_TYPOGRAPHY_H2:
        return UI_STYLE_LABEL_TITLE;
    case UI_COMP_TYPOGRAPHY_H3:
        return UI_STYLE_LABEL_TITLE;
    case UI_COMP_TYPOGRAPHY_SMALL:
        return UI_STYLE_LABEL_SMALL_MUTED;
    default:
        return UI_STYLE_LABEL_BODY;
    }
}

err_t ui_comp_typography_init(ui_comp_typography_t *p_typography, lv_obj_t *p_parent,
                              const ui_comp_typography_cfg_t *p_cfg)
{
    if (p_typography == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_typography->p_root = lv_label_create(p_parent);
    if (p_typography->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_typography->level = p_cfg->level;
    lv_obj_remove_style_all(p_typography->p_root);
    lv_obj_add_style(p_typography->p_root,
                     ui_theme_style(ui_comp_typography_style(p_cfg->level)),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_typography->p_root, (p_cfg->p_text == NULL) ? "" : p_cfg->p_text);
    lv_obj_set_size(p_typography->p_root, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    return ERR_OK;
}

void ui_comp_typography_destroy(ui_comp_typography_t *p_typography)
{
    if (p_typography == NULL) {
        return;
    }
    if (p_typography->p_root != NULL) {
        lv_obj_del(p_typography->p_root);
        p_typography->p_root = NULL;
    }
}

void ui_comp_typography_set_text(ui_comp_typography_t *p_typography,
                                 const char *p_text_value)
{
    if (p_typography == NULL || p_typography->p_root == NULL) {
        return;
    }
    lv_label_set_text(p_typography->p_root, (p_text_value == NULL) ? "" : p_text_value);
}
