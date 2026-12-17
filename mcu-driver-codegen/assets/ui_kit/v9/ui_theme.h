/**
 * @file    ui_theme.h
 * @brief   LVGL v9 UI Kit 主题与共享样式
 * @details 深色/浅色使用同一套语义 token；运行期切换由 ui_theme_set_mode() 完成。
 *          组件不写死颜色，也不按主题写分支。
 */
#ifndef UI_THEME_H
#define UI_THEME_H

#include <stdbool.h>
#include <stdint.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    UI_THEME_DARK = 0,
    UI_THEME_LIGHT
} ui_theme_mode_t;

typedef enum {
    UI_COLOR_BG = 0,
    UI_COLOR_SURFACE,
    UI_COLOR_SURFACE_2,
    UI_COLOR_TEXT,
    UI_COLOR_MUTED,
    UI_COLOR_LINE,
    UI_COLOR_PRIMARY,
    UI_COLOR_PRIMARY_PRESSED,
    UI_COLOR_PRIMARY_INK,
    UI_COLOR_ACCENT,
    UI_COLOR_SUCCESS,
    UI_COLOR_WARNING,
    UI_COLOR_DANGER,
    UI_COLOR_DISABLED,
    UI_COLOR_DISABLED_SURFACE,
    UI_COLOR_FOCUS,
    UI_COLOR_OVERLAY,
    UI_COLOR_COUNT
} ui_color_id_t;

typedef enum {
    UI_STYLE_PLAIN = 0,
    UI_STYLE_BAR,
    UI_STYLE_CARD,
    UI_STYLE_DIALOG,
    UI_STYLE_OVERLAY,
    UI_STYLE_METRIC,
    UI_STYLE_BUTTON_PRIMARY,
    UI_STYLE_BUTTON_PRIMARY_PRESSED,
    UI_STYLE_BUTTON_SECONDARY,
    UI_STYLE_BUTTON_SECONDARY_PRESSED,
    UI_STYLE_BUTTON_DANGER,
    UI_STYLE_BUTTON_DANGER_PRESSED,
    UI_STYLE_BUTTON_DISABLED,
    UI_STYLE_BUTTON_FOCUS,
    UI_STYLE_LABEL_BODY,
    UI_STYLE_LABEL_BODY_MUTED,
    UI_STYLE_LABEL_SMALL_MUTED,
    UI_STYLE_LABEL_TITLE,
    UI_STYLE_LABEL_TITLE_DANGER,
    UI_STYLE_LABEL_LARGE,
    UI_STYLE_LABEL_ON_PRIMARY,
    UI_STYLE_LABEL_DANGER,
    UI_STYLE_LABEL_DISABLED,
    UI_STYLE_LABEL_SMALL_PRIMARY,
    UI_STYLE_LABEL_SMALL_ACCENT,
    UI_STYLE_LABEL_SMALL_WARNING,
    UI_STYLE_LABEL_SMALL_DANGER,
    UI_STYLE_SWITCH_TRACK,
    UI_STYLE_SWITCH_INDICATOR,
    UI_STYLE_SWITCH_KNOB,
    UI_STYLE_SLIDER_TRACK,
    UI_STYLE_SLIDER_INDICATOR,
    UI_STYLE_SLIDER_KNOB,
    UI_STYLE_PROGRESS_TRACK,
    UI_STYLE_PROGRESS_INDICATOR,
    UI_STYLE_CHECKBOX_BOX,
    UI_STYLE_CHECKBOX_BOX_CHECKED,
    UI_STYLE_ARC_MAIN,
    UI_STYLE_ARC_INDICATOR,
    UI_STYLE_ARC_KNOB,
    UI_STYLE_TEXTAREA,
    UI_STYLE_TEXTAREA_PLACEHOLDER,
    UI_STYLE_DROPDOWN,
    UI_STYLE_DROPDOWN_LIST,
    UI_STYLE_DROPDOWN_SELECTED,
    UI_STYLE_LIST,
    UI_STYLE_LIST_ITEM,
    UI_STYLE_LIST_ITEM_PRESSED,
    UI_STYLE_LED,
    UI_STYLE_LED_ON,
    UI_STYLE_ROLLER,
    UI_STYLE_ROLLER_SELECTED,
    UI_STYLE_SPINBOX,
    UI_STYLE_SPINBOX_CURSOR,
    UI_STYLE_TABLE,
    UI_STYLE_TABLE_CELL,
    UI_STYLE_CHART,
    UI_STYLE_CHART_SERIES,
    UI_STYLE_CHART_TICKS,
    UI_STYLE_KEYBOARD,
    UI_STYLE_KEYBOARD_BTN,
    UI_STYLE_KEYBOARD_BTN_PRESSED,
    UI_STYLE_BADGE_NEUTRAL,
    UI_STYLE_BADGE_INFO,
    UI_STYLE_BADGE_WARNING,
    UI_STYLE_BADGE_DANGER,
    UI_STYLE_BANNER_NEUTRAL,
    UI_STYLE_BANNER_INFO,
    UI_STYLE_BANNER_WARNING,
    UI_STYLE_BANNER_DANGER,
    UI_STYLE_SEGMENTED,
    UI_STYLE_SEGMENTED_ITEM,
    UI_STYLE_SEGMENTED_ITEM_CHECKED,
    UI_STYLE_DIVIDER,
    UI_STYLE_SCREEN,
    UI_STYLE_COUNT
} ui_style_id_t;

typedef struct {
    const lv_font_t *p_small;
    const lv_font_t *p_body;
    const lv_font_t *p_title;
    const lv_font_t *p_large;
} ui_theme_fonts_t;

err_t ui_theme_init(ui_theme_mode_t mode, const ui_theme_fonts_t *p_fonts);
err_t ui_theme_set_mode(ui_theme_mode_t mode);
ui_theme_mode_t ui_theme_get_mode(void);
bool ui_theme_is_ready(void);

lv_style_t *ui_theme_style(ui_style_id_t id);
lv_color_t ui_theme_color(ui_color_id_t id);

#ifdef __cplusplus
}
#endif

#endif /* UI_THEME_H */
