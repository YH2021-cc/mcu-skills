/**
 * @file    ui_comp_input_tag.c
 * @brief   LVGL v8 标签输入
 */
#include <string.h>
#include "ui_comp_input_tag.h"
#include "ui_theme.h"

static void ui_comp_input_tag_add_cb(ui_comp_button_t *p_button, void *p_ctx)
{
    ui_comp_input_tag_t *p_input_tag;
    const char *p_text;
    char tag_text[64];

    (void)p_button;
    p_input_tag = (ui_comp_input_tag_t *)p_ctx;
    if (p_input_tag == NULL ||
        p_input_tag->tag_count >= UI_COMP_INPUT_TAG_MAX_TAGS) {
        return;
    }
    p_text = ui_comp_textarea_get_text(&p_input_tag->input);
    if (p_text == NULL || p_text[0] == '\0') {
        return;
    }
    (void)strncpy(tag_text, p_text, sizeof(tag_text) - 1U);
    tag_text[sizeof(tag_text) - 1U] = '\0';
    if (ui_comp_tag_init(&p_input_tag->tags[p_input_tag->tag_count],
                         p_input_tag->p_tags,
                         &(ui_comp_tag_cfg_t){ .p_text = tag_text,
                                               .severity = UI_COMP_TAG_NEUTRAL,
                                               .closable = false }) != ERR_OK) {
        return;
    }
    p_input_tag->tag_count++;
    ui_comp_textarea_set_text(&p_input_tag->input, "");
    if (p_input_tag->cb != NULL) {
        p_input_tag->cb(p_input_tag, tag_text, p_input_tag->p_ctx);
    }
}

err_t ui_comp_input_tag_init(ui_comp_input_tag_t *p_input_tag, lv_obj_t *p_parent,
                             const ui_comp_input_tag_cfg_t *p_cfg)
{
    uint32_t i;
    ui_comp_textarea_cfg_t textarea_cfg = {0};
    ui_comp_button_cfg_t button_cfg = {0};

    if (p_input_tag == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_input_tag->p_root = lv_obj_create(p_parent);
    if (p_input_tag->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_input_tag->p_tags = NULL;
    p_input_tag->input.p_root = NULL;
    p_input_tag->add.p_root = NULL;
    p_input_tag->tag_count = 0U;
    p_input_tag->cb = p_cfg->cb;
    p_input_tag->p_ctx = p_cfg->p_ctx;
    lv_obj_remove_style_all(p_input_tag->p_root);
    lv_obj_add_style(p_input_tag->p_root, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_input_tag->p_root, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_input_tag->p_root, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(p_input_tag->p_root, 6, 0);
    lv_obj_clear_flag(p_input_tag->p_root, LV_OBJ_FLAG_SCROLLABLE);

    p_input_tag->p_tags = lv_obj_create(p_input_tag->p_root);
    if (p_input_tag->p_tags == NULL) {
        ui_comp_input_tag_destroy(p_input_tag);
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_input_tag->p_tags);
    lv_obj_add_style(p_input_tag->p_tags, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_input_tag->p_tags, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_input_tag->p_tags, LV_FLEX_FLOW_ROW_WRAP);
    lv_obj_set_style_pad_column(p_input_tag->p_tags, 6, 0);
    lv_obj_set_style_pad_row(p_input_tag->p_tags, 4, 0);
    lv_obj_clear_flag(p_input_tag->p_tags, LV_OBJ_FLAG_SCROLLABLE);

    if (p_cfg->pp_tags != NULL) {
        for (i = 0U; i < p_cfg->count && i < UI_COMP_INPUT_TAG_MAX_TAGS; i++) {
            if (p_cfg->pp_tags[i] == NULL) {
                continue;
            }
            if (ui_comp_tag_init(&p_input_tag->tags[p_input_tag->tag_count],
                                 p_input_tag->p_tags,
                                 &(ui_comp_tag_cfg_t){ .p_text = p_cfg->pp_tags[i],
                                                       .severity = UI_COMP_TAG_NEUTRAL,
                                                       .closable = false }) == ERR_OK) {
                p_input_tag->tag_count++;
            }
        }
    }

    lv_obj_t *p_input_row = lv_obj_create(p_input_tag->p_root);
    if (p_input_row == NULL) {
        ui_comp_input_tag_destroy(p_input_tag);
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_input_row);
    lv_obj_add_style(p_input_row, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_input_row, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_input_row, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_column(p_input_row, 6, 0);
    lv_obj_clear_flag(p_input_row, LV_OBJ_FLAG_SCROLLABLE);

    textarea_cfg.p_placeholder = "Add tag";
    textarea_cfg.one_line = true;
    textarea_cfg.width = 200;
    textarea_cfg.height = 40;
    if (ui_comp_textarea_init(&p_input_tag->input, p_input_row, &textarea_cfg) != ERR_OK) {
        ui_comp_input_tag_destroy(p_input_tag);
        return ERR_NO_MEM;
    }
    button_cfg.p_text = "Add";
    button_cfg.variant = UI_COMP_BUTTON_SECONDARY;
    button_cfg.width = 56;
    button_cfg.height = 40;
    button_cfg.cb = ui_comp_input_tag_add_cb;
    button_cfg.p_ctx = p_input_tag;
    if (ui_comp_button_init(&p_input_tag->add, p_input_row, &button_cfg) != ERR_OK) {
        ui_comp_input_tag_destroy(p_input_tag);
        return ERR_NO_MEM;
    }
    return ERR_OK;
}

void ui_comp_input_tag_destroy(ui_comp_input_tag_t *p_input_tag)
{
    if (p_input_tag == NULL) {
        return;
    }
    if (p_input_tag->p_root != NULL) {
        lv_obj_del(p_input_tag->p_root);
        p_input_tag->p_root = NULL;
    }
    p_input_tag->p_tags = NULL;
    p_input_tag->input.p_root = NULL;
    p_input_tag->add.p_root = NULL;
    p_input_tag->tag_count = 0U;
    p_input_tag->cb = NULL;
    p_input_tag->p_ctx = NULL;
}
