/**
 * @file    ui_comp_divider.c
 * @brief   LVGL v8 分割线组件
 */
#include "ui_comp_divider.h"
#include "ui_theme.h"

static lv_obj_t *ui_comp_divider_line(lv_obj_t *p_parent)
{
    lv_obj_t *p_line;

    p_line = lv_obj_create(p_parent);
    if (p_line == NULL) {
        return NULL;
    }
    lv_obj_remove_style_all(p_line);
    lv_obj_add_style(p_line, ui_theme_style(UI_STYLE_DIVIDER),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    return p_line;
}

err_t ui_comp_divider_init(ui_comp_divider_t *p_divider, lv_obj_t *p_parent,
                           const ui_comp_divider_cfg_t *p_cfg)
{
    if (p_divider == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_divider->p_root = NULL;
    p_divider->p_line_a = NULL;
    p_divider->p_line_b = NULL;
    p_divider->p_label = NULL;
    p_divider->vertical = p_cfg->vertical;

    if (p_cfg->vertical || p_cfg->p_text == NULL) {
        p_divider->p_root = ui_comp_divider_line(p_parent);
        if (p_divider->p_root == NULL) {
            return ERR_NO_MEM;
        }
        p_divider->p_line_a = p_divider->p_root;
        if (p_cfg->vertical) {
            lv_obj_set_size(p_divider->p_root,
                            (p_cfg->width == 0) ? 1 : p_cfg->width,
                            (p_cfg->height == 0) ? lv_pct(100) : p_cfg->height);
        } else {
            lv_obj_set_size(p_divider->p_root,
                            (p_cfg->width == 0) ? lv_pct(100) : p_cfg->width,
                            (p_cfg->height == 0) ? 1 : p_cfg->height);
        }
        return ERR_OK;
    }

    p_divider->p_root = lv_obj_create(p_parent);
    if (p_divider->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_divider->p_root);
    lv_obj_add_style(p_divider->p_root, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_divider->p_root,
                    (p_cfg->width == 0) ? lv_pct(100) : p_cfg->width,
                    (p_cfg->height == 0) ? LV_SIZE_CONTENT : p_cfg->height);
    lv_obj_set_flex_flow(p_divider->p_root, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(p_divider->p_root, LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(p_divider->p_root, 8, 0);
    lv_obj_clear_flag(p_divider->p_root, LV_OBJ_FLAG_SCROLLABLE);

    p_divider->p_line_a = ui_comp_divider_line(p_divider->p_root);
    p_divider->p_line_b = ui_comp_divider_line(p_divider->p_root);
    p_divider->p_label = lv_label_create(p_divider->p_root);
    if (p_divider->p_line_a == NULL || p_divider->p_line_b == NULL ||
        p_divider->p_label == NULL) {
        ui_comp_divider_destroy(p_divider);
        return ERR_NO_MEM;
    }
    lv_obj_set_size(p_divider->p_line_a, 1, 1);
    lv_obj_set_size(p_divider->p_line_b, 1, 1);
    lv_obj_set_flex_grow(p_divider->p_line_a, 1);
    lv_obj_set_flex_grow(p_divider->p_line_b, 1);
    lv_obj_set_style_bg_opa(p_divider->p_line_a, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_opa(p_divider->p_line_b, LV_OPA_COVER, 0);
    lv_obj_remove_style_all(p_divider->p_label);
    lv_obj_add_style(p_divider->p_label, ui_theme_style(UI_STYLE_LABEL_SMALL_MUTED),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_divider->p_label, p_cfg->p_text);
    return ERR_OK;
}

void ui_comp_divider_destroy(ui_comp_divider_t *p_divider)
{
    if (p_divider == NULL) {
        return;
    }
    if (p_divider->p_root != NULL) {
        lv_obj_del(p_divider->p_root);
        p_divider->p_root = NULL;
    }
    p_divider->p_line_a = NULL;
    p_divider->p_line_b = NULL;
    p_divider->p_label = NULL;
}
