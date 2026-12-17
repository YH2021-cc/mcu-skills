/**
 * @file    ui_comp_avatar.c
 * @brief   LVGL v8 文字头像
 */
#include "ui_comp_avatar.h"
#include "ui_theme.h"

err_t ui_comp_avatar_init(ui_comp_avatar_t *p_avatar, lv_obj_t *p_parent,
                          const ui_comp_avatar_cfg_t *p_cfg)
{
    int32_t size;

    if (p_avatar == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    size = (p_cfg->size == 0) ? 40 : p_cfg->size;
    p_avatar->p_root = lv_obj_create(p_parent);
    if (p_avatar->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_avatar->p_root);
    lv_obj_add_style(p_avatar->p_root, ui_theme_style(UI_STYLE_CARD),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_avatar->p_root, size, size);
    lv_obj_set_style_radius(p_avatar->p_root,
                            p_cfg->round ? LV_RADIUS_CIRCLE : 8, 0);
    lv_obj_set_style_pad_all(p_avatar->p_root, 0, 0);
    lv_obj_clear_flag(p_avatar->p_root, LV_OBJ_FLAG_SCROLLABLE);
    p_avatar->p_label = lv_label_create(p_avatar->p_root);
    if (p_avatar->p_label == NULL) {
        lv_obj_del(p_avatar->p_root);
        p_avatar->p_root = NULL;
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_avatar->p_label);
    lv_obj_add_style(p_avatar->p_label, ui_theme_style(UI_STYLE_LABEL_BODY),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_avatar->p_label, (p_cfg->p_text == NULL) ? "" : p_cfg->p_text);
    lv_obj_center(p_avatar->p_label);
    return ERR_OK;
}

void ui_comp_avatar_destroy(ui_comp_avatar_t *p_avatar)
{
    if (p_avatar == NULL) {
        return;
    }
    if (p_avatar->p_root != NULL) {
        lv_obj_del(p_avatar->p_root);
        p_avatar->p_root = NULL;
    }
    p_avatar->p_label = NULL;
}

void ui_comp_avatar_set_text(ui_comp_avatar_t *p_avatar, const char *p_text)
{
    if (p_avatar == NULL || p_avatar->p_label == NULL) {
        return;
    }
    lv_label_set_text(p_avatar->p_label, (p_text == NULL) ? "" : p_text);
}
