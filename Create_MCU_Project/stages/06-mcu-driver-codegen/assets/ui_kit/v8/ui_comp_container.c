/**
 * @file    ui_comp_container.c
 * @brief   LVGL v8 布局容器组件
 */
#include "ui_comp_container.h"
#include "ui_theme.h"

static lv_obj_t *ui_comp_container_label(lv_obj_t *p_parent, const char *p_text,
                                          ui_style_id_t style_id)
{
    lv_obj_t *p_label;

    p_label = lv_label_create(p_parent);
    if (p_label == NULL) {
        return NULL;
    }
    lv_obj_remove_style_all(p_label);
    lv_obj_add_style(p_label, ui_theme_style(style_id),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_label, (p_text == NULL) ? "" : p_text);
    return p_label;
}

err_t ui_comp_container_init(ui_comp_container_t *p_container, lv_obj_t *p_parent,
                             const ui_comp_container_cfg_t *p_cfg)
{
    if (p_container == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_container->p_root = lv_obj_create(p_parent);
    if (p_container->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_container->p_header = NULL;
    p_container->p_body = NULL;
    p_container->p_footer = NULL;
    lv_obj_remove_style_all(p_container->p_root);
    lv_obj_add_style(p_container->p_root, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_container->p_root,
                    (p_cfg->width == 0) ? lv_pct(100) : p_cfg->width,
                    (p_cfg->height == 0) ? lv_pct(100) : p_cfg->height);
    lv_obj_set_flex_flow(p_container->p_root, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(p_container->p_root, p_cfg->gap, 0);
    lv_obj_clear_flag(p_container->p_root, LV_OBJ_FLAG_SCROLLABLE);

    if (p_cfg->p_header != NULL) {
        p_container->p_header =
            ui_comp_container_label(p_container->p_root, p_cfg->p_header,
                                    UI_STYLE_LABEL_BODY);
        if (p_container->p_header == NULL) {
            ui_comp_container_destroy(p_container);
            return ERR_NO_MEM;
        }
    }

    p_container->p_body = lv_obj_create(p_container->p_root);
    if (p_container->p_body == NULL) {
        ui_comp_container_destroy(p_container);
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_container->p_body);
    lv_obj_add_style(p_container->p_body, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_width(p_container->p_body, lv_pct(100));
    lv_obj_set_flex_grow(p_container->p_body, 1);
    lv_obj_clear_flag(p_container->p_body, LV_OBJ_FLAG_SCROLLABLE);

    if (p_cfg->p_footer != NULL) {
        p_container->p_footer =
            ui_comp_container_label(p_container->p_root, p_cfg->p_footer,
                                    UI_STYLE_LABEL_SMALL_MUTED);
        if (p_container->p_footer == NULL) {
            ui_comp_container_destroy(p_container);
            return ERR_NO_MEM;
        }
    }
    return ERR_OK;
}

void ui_comp_container_destroy(ui_comp_container_t *p_container)
{
    if (p_container == NULL) {
        return;
    }
    if (p_container->p_root != NULL) {
        lv_obj_del(p_container->p_root);
        p_container->p_root = NULL;
    }
    p_container->p_header = NULL;
    p_container->p_body = NULL;
    p_container->p_footer = NULL;
}
