/**
 * @file    ui_comp_autocomplete.c
 * @brief   LVGL v8 自动补全输入
 */
#include <string.h>
#include "ui_comp_autocomplete.h"
#include "ui_theme.h"

static void ui_comp_autocomplete_textarea_cb(ui_comp_textarea_t *p_textarea,
                                             void *p_ctx)
{
    ui_comp_autocomplete_t *p_autocomplete;

    (void)p_textarea;
    p_autocomplete = (ui_comp_autocomplete_t *)p_ctx;
    if (p_autocomplete != NULL && p_autocomplete->cb != NULL) {
        p_autocomplete->cb(p_autocomplete,
                           ui_comp_textarea_get_text(&p_autocomplete->input),
                           p_autocomplete->p_ctx);
    }
}

static void ui_comp_autocomplete_get_option(const char *p_options, uint32_t index,
                                            char *p_out, size_t out_size)
{
    size_t i = 0U;
    size_t k = 0U;
    uint32_t line = 0U;

    if (p_out == NULL || out_size == 0U) {
        return;
    }
    p_out[0] = '\0';
    if (p_options == NULL) {
        return;
    }
    while (p_options[i] != '\0' && line < index) {
        if (p_options[i] == '\n') {
            line++;
        }
        i++;
    }
    while (p_options[i] != '\0' && p_options[i] != '\n' && k < out_size - 1U) {
        p_out[k] = p_options[i];
        i++;
        k++;
    }
    p_out[k] = '\0';
}

static void ui_comp_autocomplete_dropdown_cb(ui_comp_dropdown_t *p_dropdown,
                                             void *p_ctx)
{
    ui_comp_autocomplete_t *p_autocomplete;
    char option[64];
    uint32_t selected;

    (void)p_dropdown;
    p_autocomplete = (ui_comp_autocomplete_t *)p_ctx;
    if (p_autocomplete == NULL) {
        return;
    }
    selected = ui_comp_dropdown_get_selected(&p_autocomplete->suggestions);
    ui_comp_autocomplete_get_option(p_autocomplete->p_candidates, selected,
                                    option, sizeof(option));
    ui_comp_textarea_set_text(&p_autocomplete->input, option);
    if (p_autocomplete->cb != NULL) {
        p_autocomplete->cb(p_autocomplete, option, p_autocomplete->p_ctx);
    }
}

err_t ui_comp_autocomplete_init(ui_comp_autocomplete_t *p_autocomplete,
                                lv_obj_t *p_parent,
                                const ui_comp_autocomplete_cfg_t *p_cfg)
{
    int32_t width;
    ui_comp_textarea_cfg_t textarea_cfg = {0};
    ui_comp_dropdown_cfg_t dropdown_cfg = {0};

    if (p_autocomplete == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    width = (p_cfg->width == 0) ? 180 : p_cfg->width;
    p_autocomplete->p_root = lv_obj_create(p_parent);
    if (p_autocomplete->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_autocomplete->input.p_root = NULL;
    p_autocomplete->suggestions.p_root = NULL;
    p_autocomplete->p_candidates = p_cfg->p_candidates;
    p_autocomplete->cb = p_cfg->cb;
    p_autocomplete->p_ctx = p_cfg->p_ctx;
    lv_obj_remove_style_all(p_autocomplete->p_root);
    lv_obj_add_style(p_autocomplete->p_root, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_autocomplete->p_root, width, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_autocomplete->p_root, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(p_autocomplete->p_root, 4, 0);
    lv_obj_clear_flag(p_autocomplete->p_root, LV_OBJ_FLAG_SCROLLABLE);

    textarea_cfg.p_text = p_cfg->p_value;
    textarea_cfg.p_placeholder = "Type...";
    textarea_cfg.one_line = true;
    textarea_cfg.width = width;
    textarea_cfg.height = 40;
    textarea_cfg.cb = ui_comp_autocomplete_textarea_cb;
    textarea_cfg.p_ctx = p_autocomplete;
    if (ui_comp_textarea_init(&p_autocomplete->input, p_autocomplete->p_root,
                              &textarea_cfg) != ERR_OK) {
        ui_comp_autocomplete_destroy(p_autocomplete);
        return ERR_NO_MEM;
    }
    dropdown_cfg.p_options = (p_cfg->p_candidates == NULL) ? "" : p_cfg->p_candidates;
    dropdown_cfg.selected = 0U;
    dropdown_cfg.width = width;
    dropdown_cfg.height = 36;
    dropdown_cfg.cb = ui_comp_autocomplete_dropdown_cb;
    dropdown_cfg.p_ctx = p_autocomplete;
    if (ui_comp_dropdown_init(&p_autocomplete->suggestions,
                              p_autocomplete->p_root, &dropdown_cfg) != ERR_OK) {
        ui_comp_autocomplete_destroy(p_autocomplete);
        return ERR_NO_MEM;
    }
    return ERR_OK;
}

void ui_comp_autocomplete_destroy(ui_comp_autocomplete_t *p_autocomplete)
{
    if (p_autocomplete == NULL) {
        return;
    }
    if (p_autocomplete->p_root != NULL) {
        lv_obj_del(p_autocomplete->p_root);
        p_autocomplete->p_root = NULL;
    }
    p_autocomplete->input.p_root = NULL;
    p_autocomplete->suggestions.p_root = NULL;
    p_autocomplete->p_candidates = NULL;
    p_autocomplete->cb = NULL;
    p_autocomplete->p_ctx = NULL;
}

void ui_comp_autocomplete_set_text(ui_comp_autocomplete_t *p_autocomplete,
                                   const char *p_text)
{
    if (p_autocomplete == NULL) {
        return;
    }
    ui_comp_textarea_set_text(&p_autocomplete->input, p_text);
}

const char *ui_comp_autocomplete_get_text(
    const ui_comp_autocomplete_t *p_autocomplete)
{
    if (p_autocomplete == NULL) {
        return "";
    }
    return ui_comp_textarea_get_text(&p_autocomplete->input);
}
