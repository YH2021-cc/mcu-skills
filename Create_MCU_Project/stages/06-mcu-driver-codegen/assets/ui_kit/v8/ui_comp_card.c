/**
 * @file    ui_comp_card.c
 * @brief   LVGL v8 卡片容器组件
 */
#include "ui_comp_card.h"
#include "ui_theme.h"

err_t ui_comp_card_init(ui_comp_card_t *p_card, lv_obj_t *p_parent,
                        const ui_comp_card_cfg_t *p_cfg)
{
    lv_obj_t *p_title;
    lv_style_t *p_style;

    if (p_card == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }

    p_card->p_root = lv_obj_create(p_parent);
    if (p_card->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_card->p_root);
    p_style = ui_theme_style(UI_STYLE_CARD);
    lv_obj_add_style(p_card->p_root, p_style, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_card->p_root, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(p_card->p_root, LV_FLEX_FLOW_COLUMN);
    lv_obj_clear_flag(p_card->p_root, LV_OBJ_FLAG_SCROLLABLE);

    if (p_cfg->p_title != NULL) {
        p_title = lv_label_create(p_card->p_root);
        if (p_title == NULL) {
            lv_obj_del(p_card->p_root);
            p_card->p_root = NULL;
            return ERR_NO_MEM;
        }
        lv_obj_remove_style_all(p_title);
        p_style = ui_theme_style(UI_STYLE_LABEL_TITLE);
        lv_obj_add_style(p_title, p_style, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_label_set_text(p_title, p_cfg->p_title);
    }
    return ERR_OK;
}

void ui_comp_card_destroy(ui_comp_card_t *p_card)
{
    if (p_card == NULL) {
        return;
    }
    if (p_card->p_root != NULL) {
        lv_obj_del(p_card->p_root);
        p_card->p_root = NULL;
    }
}
