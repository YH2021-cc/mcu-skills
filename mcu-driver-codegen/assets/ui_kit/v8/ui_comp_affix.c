/**
 * @file    ui_comp_affix.c
 * @brief   LVGL v8 固钉
 */
#include "ui_comp_affix.h"
#include "ui_theme.h"

static void ui_comp_affix_scroll_cb(lv_event_t *p_event)
{
    ui_comp_affix_t *p_affix;

    p_affix = (ui_comp_affix_t *)lv_event_get_user_data(p_event);
    if (p_affix == NULL || p_affix->p_root == NULL ||
        p_affix->p_parent == NULL) {
        return;
    }
    lv_obj_set_y(p_affix->p_root,
                 p_affix->offset + lv_obj_get_scroll_y(p_affix->p_parent));
}

err_t ui_comp_affix_init(ui_comp_affix_t *p_affix, lv_obj_t *p_parent,
                         const ui_comp_affix_cfg_t *p_cfg)
{
    if (p_affix == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    p_affix->p_parent = p_parent;
    p_affix->offset = p_cfg->offset;
    p_affix->p_root = lv_obj_create(p_parent);
    if (p_affix->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_affix->p_root);
    lv_obj_add_style(p_affix->p_root, ui_theme_style(UI_STYLE_PLAIN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_affix->p_root,
                    (p_cfg->width == 0) ? lv_pct(100) : p_cfg->width,
                    (p_cfg->height == 0) ? LV_SIZE_CONTENT : p_cfg->height);
    lv_obj_add_flag(p_affix->p_root, LV_OBJ_FLAG_IGNORE_LAYOUT);
    lv_obj_set_pos(p_affix->p_root, 0, p_cfg->offset);
    lv_obj_clear_flag(p_affix->p_root, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(p_parent, ui_comp_affix_scroll_cb,
                        LV_EVENT_SCROLL, p_affix);
    return ERR_OK;
}

void ui_comp_affix_destroy(ui_comp_affix_t *p_affix)
{
    if (p_affix == NULL) {
        return;
    }
    if (p_affix->p_root != NULL) {
        lv_obj_del(p_affix->p_root);
        p_affix->p_root = NULL;
    }
    p_affix->p_parent = NULL;
}

void ui_comp_affix_set_offset(ui_comp_affix_t *p_affix, int32_t offset)
{
    if (p_affix == NULL || p_affix->p_root == NULL) {
        return;
    }
    p_affix->offset = offset;
    lv_obj_set_y(p_affix->p_root, offset);
}
