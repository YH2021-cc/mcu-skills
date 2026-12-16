/**
 * @file    ui_comp_list.c
 * @brief   LVGL v9 列表组件（flex column；v9.6 已弃用 lv_list）
 */
#include "ui_comp_list.h"
#include "ui_theme.h"

static void ui_comp_list_item_event_cb(lv_event_t *p_event)
{
    ui_comp_list_item_t *p_item;

    p_item = (ui_comp_list_item_t *)lv_event_get_user_data(p_event);
    if (p_item != NULL && p_item->p_list != NULL && p_item->p_list->cb != NULL) {
        p_item->p_list->cb(p_item->p_list, p_item->index, p_item->p_list->p_ctx);
    }
}

err_t ui_comp_list_init(ui_comp_list_t *p_list, lv_obj_t *p_parent,
                        int32_t width, int32_t height,
                        ui_comp_list_cb_t cb, void *p_ctx)
{
    lv_obj_t *p_root;

    if (p_list == NULL || p_parent == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }

    p_list->p_root = lv_obj_create(p_parent);
    if (p_list->p_root == NULL) {
        return ERR_NO_MEM;
    }
    p_list->item_count = 0U;
    p_list->cb = cb;
    p_list->p_ctx = p_ctx;

    p_root = p_list->p_root;
    lv_obj_remove_style_all(p_root);
    lv_obj_add_style(p_root, ui_theme_style(UI_STYLE_LIST), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_flex_flow(p_root, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(p_root, 2, 0);
    lv_obj_set_size(p_root, (width == 0) ? 160 : width, (height == 0) ? 120 : height);
    return ERR_OK;
}

void ui_comp_list_destroy(ui_comp_list_t *p_list)
{
    if (p_list == NULL) {
        return;
    }
    if (p_list->p_root != NULL) {
        lv_obj_del(p_list->p_root);
        p_list->p_root = NULL;
    }
    p_list->item_count = 0U;
    p_list->cb = NULL;
    p_list->p_ctx = NULL;
}

err_t ui_comp_list_add_text(ui_comp_list_t *p_list, const char *p_text)
{
    lv_obj_t *p_label;

    if (p_list == NULL || p_list->p_root == NULL) {
        return ERR_NOT_INIT;
    }
    p_label = lv_label_create(p_list->p_root);
    if (p_label == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_label);
    lv_obj_add_style(p_label, ui_theme_style(UI_STYLE_LABEL_SMALL_MUTED),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_label, (p_text == NULL) ? "" : p_text);
    return ERR_OK;
}

err_t ui_comp_list_add_item(ui_comp_list_t *p_list, const char *p_text)
{
    lv_obj_t *p_button;
    lv_obj_t *p_label;
    ui_comp_list_item_t *p_item;

    if (p_list == NULL || p_list->p_root == NULL) {
        return ERR_NOT_INIT;
    }
    if (p_list->item_count >= UI_COMP_LIST_MAX_ITEMS) {
        return ERR_NO_RESOURCE;
    }

    p_button = lv_button_create(p_list->p_root);
    if (p_button == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_button);
    lv_obj_add_style(p_button, ui_theme_style(UI_STYLE_LIST_ITEM),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(p_button, ui_theme_style(UI_STYLE_LIST_ITEM_PRESSED),
                     LV_PART_MAIN | LV_STATE_PRESSED);
    lv_obj_add_style(p_button, ui_theme_style(UI_STYLE_BUTTON_FOCUS),
                     LV_PART_MAIN | LV_STATE_FOCUSED);
    lv_obj_set_size(p_button, lv_pct(100), 36);
    lv_obj_set_flex_flow(p_button, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(p_button, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);

    p_label = lv_label_create(p_button);
    if (p_label == NULL) {
        lv_obj_del(p_button);
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_label);
    lv_obj_add_style(p_label, ui_theme_style(UI_STYLE_LABEL_BODY),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_label, (p_text == NULL) ? "" : p_text);
    lv_obj_set_flex_grow(p_label, 1);
    lv_obj_set_style_text_align(p_label, LV_TEXT_ALIGN_LEFT, 0);

    p_item = &p_list->items[p_list->item_count];
    p_item->p_button = p_button;
    p_item->p_list = p_list;
    p_item->index = p_list->item_count;
    p_list->item_count++;
    lv_obj_add_event_cb(p_button, ui_comp_list_item_event_cb,
                        LV_EVENT_CLICKED, p_item);
    return ERR_OK;
}
