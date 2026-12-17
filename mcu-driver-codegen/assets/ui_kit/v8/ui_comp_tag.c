/**
 * @file    ui_comp_tag.c
 * @brief   LVGL v8 标签
 */
#include "ui_comp_tag.h"
#include "ui_theme.h"

static ui_style_id_t ui_comp_tag_style(ui_comp_tag_severity_t severity)
{
    switch (severity) {
    case UI_COMP_TAG_INFO:
        return UI_STYLE_BADGE_INFO;
    case UI_COMP_TAG_WARNING:
        return UI_STYLE_BADGE_WARNING;
    case UI_COMP_TAG_DANGER:
        return UI_STYLE_BADGE_DANGER;
    default:
        return UI_STYLE_BADGE_NEUTRAL;
    }
}

static ui_style_id_t ui_comp_tag_label_style(ui_comp_tag_severity_t severity)
{
    switch (severity) {
    case UI_COMP_TAG_INFO:
        return UI_STYLE_LABEL_SMALL_ACCENT;
    case UI_COMP_TAG_WARNING:
        return UI_STYLE_LABEL_SMALL_WARNING;
    case UI_COMP_TAG_DANGER:
        return UI_STYLE_LABEL_SMALL_DANGER;
    default:
        return UI_STYLE_LABEL_SMALL_MUTED;
    }
}

static void ui_comp_tag_close_event_cb(lv_event_t *p_event)
{
    ui_comp_tag_t *p_tag;

    p_tag = (ui_comp_tag_t *)lv_event_get_user_data(p_event);
    if (p_tag != NULL && p_tag->cb != NULL) {
        p_tag->cb(p_tag, p_tag->p_ctx);
    }
}

err_t ui_comp_tag_init(ui_comp_tag_t *p_tag, lv_obj_t *p_parent,
                       const ui_comp_tag_cfg_t *p_cfg)
{
    if (p_tag == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_tag->p_root = lv_obj_create(p_parent);
    if (p_tag->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_tag->p_label = NULL;
    p_tag->p_close = NULL;
    lv_obj_remove_style_all(p_tag->p_root);
    lv_obj_add_style(p_tag->p_root, ui_theme_style(ui_comp_tag_style(p_cfg->severity)),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_tag->p_root, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_tag->p_root, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(p_tag->p_root, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(p_tag->p_root, 4, 0);
    lv_obj_clear_flag(p_tag->p_root, LV_OBJ_FLAG_SCROLLABLE);

    p_tag->p_label = lv_label_create(p_tag->p_root);
    if (p_tag->p_label == NULL) {
        ui_comp_tag_destroy(p_tag);
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_tag->p_label);
    lv_obj_add_style(p_tag->p_label,
                     ui_theme_style(ui_comp_tag_label_style(p_cfg->severity)),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_tag->p_label, (p_cfg->p_text == NULL) ? "" : p_cfg->p_text);

    if (p_cfg->closable) {
        p_tag->p_close = lv_label_create(p_tag->p_root);
        if (p_tag->p_close == NULL) {
            ui_comp_tag_destroy(p_tag);
            return ERR_NO_MEM;
        }
        lv_obj_remove_style_all(p_tag->p_close);
        lv_obj_add_style(p_tag->p_close, ui_theme_style(UI_STYLE_LABEL_SMALL_MUTED),
                         LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_label_set_text(p_tag->p_close, LV_SYMBOL_CLOSE);
        lv_obj_add_flag(p_tag->p_close, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_add_event_cb(p_tag->p_close, ui_comp_tag_close_event_cb,
                            LV_EVENT_CLICKED, p_tag);
        p_tag->cb = p_cfg->cb;
        p_tag->p_ctx = p_cfg->p_ctx;
    }
    return ERR_OK;
}

void ui_comp_tag_destroy(ui_comp_tag_t *p_tag)
{
    if (p_tag == NULL) {
        return;
    }
    if (p_tag->p_root != NULL) {
        lv_obj_del(p_tag->p_root);
        p_tag->p_root = NULL;
    }
    p_tag->p_label = NULL;
    p_tag->p_close = NULL;
    p_tag->cb = NULL;
    p_tag->p_ctx = NULL;
}

void ui_comp_tag_set_text(ui_comp_tag_t *p_tag, const char *p_text)
{
    if (p_tag == NULL || p_tag->p_label == NULL) {
        return;
    }
    lv_label_set_text(p_tag->p_label, (p_text == NULL) ? "" : p_text);
}
