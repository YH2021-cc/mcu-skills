/**
 * @file    ui_comp_menu.c
 * @brief   LVGL v8 菜单
 */
#include "ui_comp_menu.h"
#include "ui_theme.h"

static void ui_comp_menu_list_cb(ui_comp_list_t *p_list, uint32_t index, void *p_ctx)
{
    ui_comp_menu_t *p_menu;

    (void)p_list;
    p_menu = (ui_comp_menu_t *)p_ctx;
    if (p_menu != NULL && p_menu->cb != NULL) {
        p_menu->cb(p_menu, index, p_menu->p_ctx);
    }
}

err_t ui_comp_menu_init(ui_comp_menu_t *p_menu, lv_obj_t *p_parent,
                        const ui_comp_menu_cfg_t *p_cfg)
{
    uint32_t i;

    if (p_menu == NULL || p_parent == NULL || p_cfg == NULL ||
        p_cfg->pp_items == NULL || p_cfg->count == 0U) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }
    if (p_cfg->count > UI_COMP_LIST_MAX_ITEMS) {
        return ERR_INVALID_PARAM;
    }
    p_menu->p_root = NULL;
    p_menu->list.p_root = NULL;
    p_menu->cb = p_cfg->cb;
    p_menu->p_ctx = p_cfg->p_ctx;
    if (ui_comp_list_init(&p_menu->list, p_parent, p_cfg->width, p_cfg->height,
                          ui_comp_menu_list_cb, p_menu) != ERR_OK) {
        return ERR_NO_MEM;
    }
    p_menu->p_root = p_menu->list.p_root;
    for (i = 0U; i < p_cfg->count; i++) {
        if (ui_comp_list_add_item(&p_menu->list, p_cfg->pp_items[i]) != ERR_OK) {
            ui_comp_menu_destroy(p_menu);
            return ERR_NO_MEM;
        }
    }
    return ERR_OK;
}

void ui_comp_menu_destroy(ui_comp_menu_t *p_menu)
{
    if (p_menu == NULL) {
        return;
    }
    ui_comp_list_destroy(&p_menu->list);
    p_menu->p_root = NULL;
    p_menu->cb = NULL;
    p_menu->p_ctx = NULL;
}
