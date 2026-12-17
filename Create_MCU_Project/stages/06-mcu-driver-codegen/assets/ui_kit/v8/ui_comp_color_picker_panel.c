/**
 * @file    ui_comp_color_picker_panel.c
 * @brief   LVGL v8 颜色选择面板
 */
#include "ui_comp_color_picker_panel.h"
#include "ui_theme.h"

static void ui_comp_color_picker_panel_update(ui_comp_color_picker_panel_t *p_panel)
{
    uint32_t r;
    uint32_t g;
    uint32_t b;

    if (p_panel == NULL || p_panel->p_root == NULL) {
        return;
    }
    r = (uint32_t)ui_comp_slider_get_value(&p_panel->r);
    g = (uint32_t)ui_comp_slider_get_value(&p_panel->g);
    b = (uint32_t)ui_comp_slider_get_value(&p_panel->b);
    p_panel->rgb = (r << 16) | (g << 8) | b;
    if (p_panel->p_preview != NULL) {
        lv_obj_set_style_bg_color(p_panel->p_preview,
                                  lv_color_make((uint8_t)r, (uint8_t)g, (uint8_t)b), 0);
    }
    if (p_panel->p_value != NULL) {
        lv_label_set_text_fmt(p_panel->p_value, "#%02X%02X%02X",
                              (unsigned)r, (unsigned)g, (unsigned)b);
    }
}

static void ui_comp_color_picker_panel_cb(ui_comp_slider_t *p_slider, void *p_ctx)
{
    ui_comp_color_picker_panel_t *p_panel;

    (void)p_slider;
    p_panel = (ui_comp_color_picker_panel_t *)p_ctx;
    if (p_panel == NULL) {
        return;
    }
    ui_comp_color_picker_panel_update(p_panel);
    if (p_panel->cb != NULL) {
        p_panel->cb(p_panel, p_panel->rgb, p_panel->p_ctx);
    }
}

static lv_obj_t *ui_comp_color_picker_row(lv_obj_t *p_parent, const char *p_name,
                                           int32_t value,
                                           ui_comp_color_picker_panel_t *p_panel,
                                           ui_comp_slider_t *p_slider)
{
    lv_obj_t *p_row;
    lv_obj_t *p_label;
    ui_comp_slider_cfg_t slider_cfg = {0};

    p_row = lv_obj_create(p_parent);
    if (p_row == NULL) {
        return NULL;
    }
    lv_obj_remove_style_all(p_row);
    lv_obj_add_style(p_row, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_row, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_row, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(p_row, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(p_row, 6, 0);
    lv_obj_clear_flag(p_row, LV_OBJ_FLAG_SCROLLABLE);

    p_label = lv_label_create(p_row);
    if (p_label == NULL) {
        return NULL;
    }
    lv_obj_remove_style_all(p_label);
    lv_obj_add_style(p_label, ui_theme_style(UI_STYLE_LABEL_SMALL_MUTED),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_label, p_name);
    lv_obj_set_width(p_label, 14);

    slider_cfg.min = 0;
    slider_cfg.max = 255;
    slider_cfg.value = value;
    slider_cfg.width = 180;
    slider_cfg.height = 12;
    slider_cfg.cb = ui_comp_color_picker_panel_cb;
    slider_cfg.p_ctx = p_panel;
    if (ui_comp_slider_init(p_slider, p_row, &slider_cfg) != ERR_OK) {
        return NULL;
    }
    return p_row;
}

err_t ui_comp_color_picker_panel_init(ui_comp_color_picker_panel_t *p_panel,
                                      lv_obj_t *p_parent,
                                      const ui_comp_color_picker_panel_cfg_t *p_cfg)
{
    uint32_t r;
    uint32_t g;
    uint32_t b;

    if (p_panel == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_panel->p_root = lv_obj_create(p_parent);
    if (p_panel->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_panel->p_preview = NULL;
    p_panel->p_value = NULL;
    p_panel->r.p_root = NULL;
    p_panel->g.p_root = NULL;
    p_panel->b.p_root = NULL;
    p_panel->rgb = p_cfg->rgb;
    p_panel->cb = p_cfg->cb;
    p_panel->p_ctx = p_cfg->p_ctx;
    lv_obj_remove_style_all(p_panel->p_root);
    lv_obj_add_style(p_panel->p_root, ui_theme_style(UI_STYLE_CARD),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_panel->p_root,
                    (p_cfg->width == 0) ? 240 : p_cfg->width, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_panel->p_root, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(p_panel->p_root, 6, 0);
    lv_obj_clear_flag(p_panel->p_root, LV_OBJ_FLAG_SCROLLABLE);

    r = (p_cfg->rgb >> 16) & 0xFFU;
    g = (p_cfg->rgb >> 8) & 0xFFU;
    b = p_cfg->rgb & 0xFFU;
    if (ui_comp_color_picker_row(p_panel->p_root, "R", (int32_t)r, p_panel,
                                 &p_panel->r) == NULL ||
        ui_comp_color_picker_row(p_panel->p_root, "G", (int32_t)g, p_panel,
                                 &p_panel->g) == NULL ||
        ui_comp_color_picker_row(p_panel->p_root, "B", (int32_t)b, p_panel,
                                 &p_panel->b) == NULL) {
        ui_comp_color_picker_panel_destroy(p_panel);
        return ERR_NO_MEM;
    }
    p_panel->p_preview = lv_obj_create(p_panel->p_root);
    p_panel->p_value = lv_label_create(p_panel->p_root);
    if (p_panel->p_preview == NULL || p_panel->p_value == NULL) {
        ui_comp_color_picker_panel_destroy(p_panel);
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_panel->p_preview);
    lv_obj_add_style(p_panel->p_preview, ui_theme_style(UI_STYLE_CARD),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_panel->p_preview, lv_pct(100), 30);
    lv_obj_set_style_pad_all(p_panel->p_preview, 0, 0);
    lv_obj_remove_style_all(p_panel->p_value);
    lv_obj_add_style(p_panel->p_value, ui_theme_style(UI_STYLE_LABEL_SMALL_MUTED),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    ui_comp_color_picker_panel_update(p_panel);
    return ERR_OK;
}

void ui_comp_color_picker_panel_destroy(ui_comp_color_picker_panel_t *p_panel)
{
    if (p_panel == NULL) {
        return;
    }
    if (p_panel->p_root != NULL) {
        lv_obj_del(p_panel->p_root);
        p_panel->p_root = NULL;
    }
    p_panel->p_preview = NULL;
    p_panel->p_value = NULL;
    p_panel->r.p_root = NULL;
    p_panel->g.p_root = NULL;
    p_panel->b.p_root = NULL;
    p_panel->cb = NULL;
    p_panel->p_ctx = NULL;
}

void ui_comp_color_picker_panel_set_color(ui_comp_color_picker_panel_t *p_panel,
                                          uint32_t rgb)
{
    if (p_panel == NULL) {
        return;
    }
    ui_comp_slider_set_value(&p_panel->r, (int32_t)((rgb >> 16) & 0xFFU));
    ui_comp_slider_set_value(&p_panel->g, (int32_t)((rgb >> 8) & 0xFFU));
    ui_comp_slider_set_value(&p_panel->b, (int32_t)(rgb & 0xFFU));
    ui_comp_color_picker_panel_update(p_panel);
}

uint32_t ui_comp_color_picker_panel_get_color(
    const ui_comp_color_picker_panel_t *p_panel)
{
    if (p_panel == NULL) {
        return 0U;
    }
    return p_panel->rgb;
}
