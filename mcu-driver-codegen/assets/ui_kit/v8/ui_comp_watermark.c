/**
 * @file    ui_comp_watermark.c
 * @brief   LVGL v8 水印
 */
#include "ui_comp_watermark.h"
#include "ui_theme.h"

err_t ui_comp_watermark_init(ui_comp_watermark_t *p_watermark, lv_obj_t *p_parent,
                             const ui_comp_watermark_cfg_t *p_cfg)
{
    int32_t rows;
    int32_t cols;
    int32_t i;
    int32_t j;

    if (p_watermark == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    rows = (p_cfg->rows <= 0) ? 4 : p_cfg->rows;
    cols = (p_cfg->cols <= 0) ? 3 : p_cfg->cols;
    p_watermark->p_root = lv_obj_create(p_parent);
    if (p_watermark->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_watermark->p_root);
    lv_obj_add_style(p_watermark->p_root, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_watermark->p_root,
                    (p_cfg->width == 0) ? lv_pct(100) : p_cfg->width,
                    (p_cfg->height == 0) ? lv_pct(100) : p_cfg->height);
    lv_obj_clear_flag(p_watermark->p_root, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(p_watermark->p_root, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_opa(p_watermark->p_root, LV_OPA_30, 0);
    lv_obj_update_layout(p_watermark->p_root);

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            lv_obj_t *p_label = lv_label_create(p_watermark->p_root);
            if (p_label == NULL) {
                ui_comp_watermark_destroy(p_watermark);
                return ERR_NO_MEM;
            }
            lv_obj_remove_style_all(p_label);
            lv_obj_add_style(p_label, ui_theme_style(UI_STYLE_LABEL_SMALL_MUTED),
                             LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(p_label, (p_cfg->p_text == NULL) ? "" : p_cfg->p_text);
            lv_obj_set_pos(p_label,
                           (int32_t)((j * lv_obj_get_width(p_watermark->p_root)) / cols + 8),
                           (int32_t)((i * lv_obj_get_height(p_watermark->p_root)) / rows + 8));
        }
    }
    return ERR_OK;
}

void ui_comp_watermark_destroy(ui_comp_watermark_t *p_watermark)
{
    if (p_watermark == NULL) {
        return;
    }
    if (p_watermark->p_root != NULL) {
        lv_obj_del(p_watermark->p_root);
        p_watermark->p_root = NULL;
    }
}
