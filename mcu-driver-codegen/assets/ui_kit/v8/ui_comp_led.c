/**
 * @file    ui_comp_led.c
 * @brief   LVGL v8 状态灯组件（lv_obj 圆形样式）
 */
#include "ui_comp_led.h"
#include "ui_theme.h"

err_t ui_comp_led_init(ui_comp_led_t *p_led, lv_obj_t *p_parent,
                       const ui_comp_led_cfg_t *p_cfg)
{
    int32_t size;

    if (p_led == NULL || p_parent == NULL || p_cfg == NULL) {
        return ERR_NULL_PTR;
    }
    if (!ui_theme_is_ready()) {
        return ERR_NOT_INIT;
    }

    p_led->p_root = lv_obj_create(p_parent);
    if (p_led->p_root == NULL) {
        return ERR_NO_MEM;
    }
    lv_obj_remove_style_all(p_led->p_root);
    lv_obj_add_style(p_led->p_root, ui_theme_style(UI_STYLE_LED),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(p_led->p_root, ui_theme_style(UI_STYLE_LED_ON),
                     LV_PART_MAIN | LV_STATE_CHECKED);
    size = (p_cfg->size == 0) ? 12 : p_cfg->size;
    lv_obj_set_size(p_led->p_root, size, size);
    lv_obj_clear_flag(p_led->p_root, LV_OBJ_FLAG_SCROLLABLE);
    if (p_cfg->on) {
        lv_obj_add_state(p_led->p_root, LV_STATE_CHECKED);
    }
    return ERR_OK;
}

void ui_comp_led_destroy(ui_comp_led_t *p_led)
{
    if (p_led == NULL) {
        return;
    }
    if (p_led->p_root != NULL) {
        lv_obj_del(p_led->p_root);
        p_led->p_root = NULL;
    }
}

void ui_comp_led_set_on(ui_comp_led_t *p_led, bool on)
{
    if (p_led == NULL || p_led->p_root == NULL) {
        return;
    }
    if (on) {
        lv_obj_add_state(p_led->p_root, LV_STATE_CHECKED);
    } else {
        lv_obj_clear_state(p_led->p_root, LV_STATE_CHECKED);
    }
}

bool ui_comp_led_get_on(const ui_comp_led_t *p_led)
{
    if (p_led == NULL || p_led->p_root == NULL) {
        return false;
    }
    return lv_obj_has_state(p_led->p_root, LV_STATE_CHECKED);
}
