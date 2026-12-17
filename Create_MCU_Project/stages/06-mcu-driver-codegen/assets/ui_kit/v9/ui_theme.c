/**
 * @file    ui_theme.c
 * @brief   LVGL v9 UI Kit 主题与共享样式
 * @details 颜色和样式集中在这里；主题切换后通知 LVGL 重新应用样式。
 */
#include "ui_theme.h"

static const uint32_t s_palette[2][UI_COLOR_COUNT] = {
    [UI_THEME_DARK] = {
        [UI_COLOR_BG] = 0x141517U,
        [UI_COLOR_SURFACE] = 0x1F2124U,
        [UI_COLOR_SURFACE_2] = 0x292B2FU,
        [UI_COLOR_TEXT] = 0xF2EEE8U,
        [UI_COLOR_MUTED] = 0xA7A097U,
        [UI_COLOR_LINE] = 0x303237U,
        [UI_COLOR_PRIMARY] = 0xF0A35EU,
        [UI_COLOR_PRIMARY_PRESSED] = 0xD98D48U,
        [UI_COLOR_PRIMARY_INK] = 0x1E1207U,
        [UI_COLOR_ACCENT] = 0x7EC4D6U,
        [UI_COLOR_SUCCESS] = 0x82D6A5U,
        [UI_COLOR_WARNING] = 0xF0A35EU,
        [UI_COLOR_DANGER] = 0xFF7C72U,
        [UI_COLOR_DISABLED] = 0x6B665FU,
        [UI_COLOR_DISABLED_SURFACE] = 0x27292DU,
        [UI_COLOR_FOCUS] = 0xF4B57AU,
        [UI_COLOR_OVERLAY] = 0x000000U
    },
    [UI_THEME_LIGHT] = {
        [UI_COLOR_BG] = 0xF3EFE7U,
        [UI_COLOR_SURFACE] = 0xFFFFFFU,
        [UI_COLOR_SURFACE_2] = 0xE9E3D8U,
        [UI_COLOR_TEXT] = 0x221F1AU,
        [UI_COLOR_MUTED] = 0x6F6A60U,
        [UI_COLOR_LINE] = 0xD7D1C5U,
        [UI_COLOR_PRIMARY] = 0xF0A35EU,
        [UI_COLOR_PRIMARY_PRESSED] = 0xD98D48U,
        [UI_COLOR_PRIMARY_INK] = 0x1E1207U,
        [UI_COLOR_ACCENT] = 0x2E7B88U,
        [UI_COLOR_SUCCESS] = 0x1F7A4DU,
        [UI_COLOR_WARNING] = 0xA2601BU,
        [UI_COLOR_DANGER] = 0xB3261EU,
        [UI_COLOR_DISABLED] = 0x9A948AU,
        [UI_COLOR_DISABLED_SURFACE] = 0xE2DDD4U,
        [UI_COLOR_FOCUS] = 0xB86A2BU,
        [UI_COLOR_OVERLAY] = 0x000000U
    }
};

static ui_theme_mode_t s_mode = UI_THEME_DARK;
static ui_theme_fonts_t s_fonts;
static lv_style_t s_styles[UI_STYLE_COUNT];
static bool s_styles_ready = false;
static bool s_ready = false;

static void ui_theme_init_styles(void)
{
    uint32_t i;

    if (s_styles_ready) {
        return;
    }

    for (i = 0U; i < (uint32_t)UI_STYLE_COUNT; i++) {
        lv_style_init(&s_styles[i]);
    }
    s_styles_ready = true;
}

static void ui_theme_set_label(lv_style_t *p_style, const lv_font_t *p_font,
                               ui_color_id_t color)
{
    lv_style_set_text_font(p_style, p_font);
    lv_style_set_text_color(p_style, ui_theme_color(color));
}

static void ui_theme_apply_styles(void)
{
    lv_style_set_bg_opa(&s_styles[UI_STYLE_PLAIN], LV_OPA_TRANSP);
    lv_style_set_border_width(&s_styles[UI_STYLE_PLAIN], 0);
    lv_style_set_pad_all(&s_styles[UI_STYLE_PLAIN], 0);
    lv_style_set_radius(&s_styles[UI_STYLE_PLAIN], 0);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_BAR], LV_OPA_TRANSP);
    lv_style_set_border_width(&s_styles[UI_STYLE_BAR], 0);
    lv_style_set_pad_all(&s_styles[UI_STYLE_BAR], 0);
    lv_style_set_radius(&s_styles[UI_STYLE_BAR], 0);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_CARD], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_CARD], ui_theme_color(UI_COLOR_SURFACE_2));
    lv_style_set_border_width(&s_styles[UI_STYLE_CARD], 1);
    lv_style_set_border_color(&s_styles[UI_STYLE_CARD], ui_theme_color(UI_COLOR_LINE));
    lv_style_set_radius(&s_styles[UI_STYLE_CARD], 8);
    lv_style_set_pad_all(&s_styles[UI_STYLE_CARD], 8);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_DIALOG], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_DIALOG], ui_theme_color(UI_COLOR_SURFACE));
    lv_style_set_border_width(&s_styles[UI_STYLE_DIALOG], 1);
    lv_style_set_border_color(&s_styles[UI_STYLE_DIALOG], ui_theme_color(UI_COLOR_LINE));
    lv_style_set_radius(&s_styles[UI_STYLE_DIALOG], 16);
    lv_style_set_pad_all(&s_styles[UI_STYLE_DIALOG], 12);
    lv_style_set_shadow_width(&s_styles[UI_STYLE_DIALOG], 20);
    lv_style_set_shadow_offset_y(&s_styles[UI_STYLE_DIALOG], 8);
    lv_style_set_shadow_color(&s_styles[UI_STYLE_DIALOG], ui_theme_color(UI_COLOR_OVERLAY));
    lv_style_set_shadow_opa(&s_styles[UI_STYLE_DIALOG], LV_OPA_30);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_OVERLAY], LV_OPA_50);
    lv_style_set_bg_color(&s_styles[UI_STYLE_OVERLAY], ui_theme_color(UI_COLOR_OVERLAY));
    lv_style_set_border_width(&s_styles[UI_STYLE_OVERLAY], 0);
    lv_style_set_radius(&s_styles[UI_STYLE_OVERLAY], 0);
    lv_style_set_pad_all(&s_styles[UI_STYLE_OVERLAY], 0);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_METRIC], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_METRIC], ui_theme_color(UI_COLOR_SURFACE_2));
    lv_style_set_border_width(&s_styles[UI_STYLE_METRIC], 1);
    lv_style_set_border_color(&s_styles[UI_STYLE_METRIC], ui_theme_color(UI_COLOR_LINE));
    lv_style_set_radius(&s_styles[UI_STYLE_METRIC], 8);
    lv_style_set_pad_all(&s_styles[UI_STYLE_METRIC], 10);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_BUTTON_PRIMARY], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_BUTTON_PRIMARY], ui_theme_color(UI_COLOR_PRIMARY));
    lv_style_set_border_width(&s_styles[UI_STYLE_BUTTON_PRIMARY], 1);
    lv_style_set_border_color(&s_styles[UI_STYLE_BUTTON_PRIMARY], ui_theme_color(UI_COLOR_PRIMARY));
    lv_style_set_radius(&s_styles[UI_STYLE_BUTTON_PRIMARY], 8);
    lv_style_set_pad_all(&s_styles[UI_STYLE_BUTTON_PRIMARY], 10);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_BUTTON_PRIMARY_PRESSED], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_BUTTON_PRIMARY_PRESSED], ui_theme_color(UI_COLOR_PRIMARY_PRESSED));
    lv_style_set_border_color(&s_styles[UI_STYLE_BUTTON_PRIMARY_PRESSED], ui_theme_color(UI_COLOR_PRIMARY_PRESSED));

    lv_style_set_bg_opa(&s_styles[UI_STYLE_BUTTON_SECONDARY], LV_OPA_TRANSP);
    lv_style_set_border_width(&s_styles[UI_STYLE_BUTTON_SECONDARY], 1);
    lv_style_set_border_color(&s_styles[UI_STYLE_BUTTON_SECONDARY], ui_theme_color(UI_COLOR_LINE));
    lv_style_set_radius(&s_styles[UI_STYLE_BUTTON_SECONDARY], 8);
    lv_style_set_pad_all(&s_styles[UI_STYLE_BUTTON_SECONDARY], 10);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_BUTTON_SECONDARY_PRESSED], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_BUTTON_SECONDARY_PRESSED], ui_theme_color(UI_COLOR_SURFACE_2));

    lv_style_set_bg_opa(&s_styles[UI_STYLE_BUTTON_DANGER], LV_OPA_TRANSP);
    lv_style_set_border_width(&s_styles[UI_STYLE_BUTTON_DANGER], 1);
    lv_style_set_border_color(&s_styles[UI_STYLE_BUTTON_DANGER], ui_theme_color(UI_COLOR_DANGER));
    lv_style_set_radius(&s_styles[UI_STYLE_BUTTON_DANGER], 8);
    lv_style_set_pad_all(&s_styles[UI_STYLE_BUTTON_DANGER], 10);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_BUTTON_DANGER_PRESSED], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_BUTTON_DANGER_PRESSED], ui_theme_color(UI_COLOR_SURFACE_2));

    lv_style_set_bg_opa(&s_styles[UI_STYLE_BUTTON_DISABLED], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_BUTTON_DISABLED], ui_theme_color(UI_COLOR_DISABLED_SURFACE));
    lv_style_set_border_width(&s_styles[UI_STYLE_BUTTON_DISABLED], 1);
    lv_style_set_border_color(&s_styles[UI_STYLE_BUTTON_DISABLED], ui_theme_color(UI_COLOR_LINE));
    lv_style_set_radius(&s_styles[UI_STYLE_BUTTON_DISABLED], 8);
    lv_style_set_pad_all(&s_styles[UI_STYLE_BUTTON_DISABLED], 10);

    lv_style_set_outline_width(&s_styles[UI_STYLE_BUTTON_FOCUS], 2);
    lv_style_set_outline_pad(&s_styles[UI_STYLE_BUTTON_FOCUS], 2);
    lv_style_set_outline_opa(&s_styles[UI_STYLE_BUTTON_FOCUS], LV_OPA_COVER);
    lv_style_set_outline_color(&s_styles[UI_STYLE_BUTTON_FOCUS], ui_theme_color(UI_COLOR_FOCUS));

    ui_theme_set_label(&s_styles[UI_STYLE_LABEL_BODY], s_fonts.p_body, UI_COLOR_TEXT);
    ui_theme_set_label(&s_styles[UI_STYLE_LABEL_BODY_MUTED], s_fonts.p_body, UI_COLOR_MUTED);
    ui_theme_set_label(&s_styles[UI_STYLE_LABEL_SMALL_MUTED], s_fonts.p_small, UI_COLOR_MUTED);
    ui_theme_set_label(&s_styles[UI_STYLE_LABEL_TITLE], s_fonts.p_title, UI_COLOR_TEXT);
    ui_theme_set_label(&s_styles[UI_STYLE_LABEL_TITLE_DANGER], s_fonts.p_title, UI_COLOR_DANGER);
    ui_theme_set_label(&s_styles[UI_STYLE_LABEL_LARGE], s_fonts.p_large, UI_COLOR_TEXT);
    ui_theme_set_label(&s_styles[UI_STYLE_LABEL_ON_PRIMARY], s_fonts.p_body, UI_COLOR_PRIMARY_INK);
    ui_theme_set_label(&s_styles[UI_STYLE_LABEL_DANGER], s_fonts.p_body, UI_COLOR_DANGER);
    ui_theme_set_label(&s_styles[UI_STYLE_LABEL_DISABLED], s_fonts.p_body, UI_COLOR_DISABLED);
    ui_theme_set_label(&s_styles[UI_STYLE_LABEL_SMALL_PRIMARY], s_fonts.p_small, UI_COLOR_PRIMARY);
    ui_theme_set_label(&s_styles[UI_STYLE_LABEL_SMALL_ACCENT], s_fonts.p_small, UI_COLOR_ACCENT);
    ui_theme_set_label(&s_styles[UI_STYLE_LABEL_SMALL_WARNING], s_fonts.p_small, UI_COLOR_WARNING);
    ui_theme_set_label(&s_styles[UI_STYLE_LABEL_SMALL_DANGER], s_fonts.p_small, UI_COLOR_DANGER);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_SWITCH_TRACK], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_SWITCH_TRACK], ui_theme_color(UI_COLOR_SURFACE_2));
    lv_style_set_border_width(&s_styles[UI_STYLE_SWITCH_TRACK], 1);
    lv_style_set_border_color(&s_styles[UI_STYLE_SWITCH_TRACK], ui_theme_color(UI_COLOR_LINE));
    lv_style_set_radius(&s_styles[UI_STYLE_SWITCH_TRACK], LV_RADIUS_CIRCLE);
    lv_style_set_pad_all(&s_styles[UI_STYLE_SWITCH_TRACK], 0);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_SWITCH_INDICATOR], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_SWITCH_INDICATOR], ui_theme_color(UI_COLOR_PRIMARY));
    lv_style_set_radius(&s_styles[UI_STYLE_SWITCH_INDICATOR], LV_RADIUS_CIRCLE);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_SWITCH_KNOB], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_SWITCH_KNOB], ui_theme_color(UI_COLOR_PRIMARY_INK));
    lv_style_set_radius(&s_styles[UI_STYLE_SWITCH_KNOB], LV_RADIUS_CIRCLE);
    lv_style_set_pad_all(&s_styles[UI_STYLE_SWITCH_KNOB], -4);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_SLIDER_TRACK], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_SLIDER_TRACK], ui_theme_color(UI_COLOR_SURFACE_2));
    lv_style_set_radius(&s_styles[UI_STYLE_SLIDER_TRACK], LV_RADIUS_CIRCLE);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_SLIDER_INDICATOR], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_SLIDER_INDICATOR], ui_theme_color(UI_COLOR_PRIMARY));
    lv_style_set_radius(&s_styles[UI_STYLE_SLIDER_INDICATOR], LV_RADIUS_CIRCLE);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_SLIDER_KNOB], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_SLIDER_KNOB], ui_theme_color(UI_COLOR_TEXT));
    lv_style_set_radius(&s_styles[UI_STYLE_SLIDER_KNOB], LV_RADIUS_CIRCLE);
    lv_style_set_pad_all(&s_styles[UI_STYLE_SLIDER_KNOB], 6);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_PROGRESS_TRACK], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_PROGRESS_TRACK], ui_theme_color(UI_COLOR_SURFACE_2));
    lv_style_set_border_width(&s_styles[UI_STYLE_PROGRESS_TRACK], 0);
    lv_style_set_radius(&s_styles[UI_STYLE_PROGRESS_TRACK], 4);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_PROGRESS_INDICATOR], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_PROGRESS_INDICATOR], ui_theme_color(UI_COLOR_PRIMARY));
    lv_style_set_radius(&s_styles[UI_STYLE_PROGRESS_INDICATOR], 4);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_CHECKBOX_BOX], LV_OPA_TRANSP);
    lv_style_set_border_width(&s_styles[UI_STYLE_CHECKBOX_BOX], 2);
    lv_style_set_border_color(&s_styles[UI_STYLE_CHECKBOX_BOX], ui_theme_color(UI_COLOR_PRIMARY));
    lv_style_set_radius(&s_styles[UI_STYLE_CHECKBOX_BOX], 4);
    lv_style_set_pad_all(&s_styles[UI_STYLE_CHECKBOX_BOX], 3);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_CHECKBOX_BOX_CHECKED], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_CHECKBOX_BOX_CHECKED], ui_theme_color(UI_COLOR_PRIMARY));
    lv_style_set_border_color(&s_styles[UI_STYLE_CHECKBOX_BOX_CHECKED], ui_theme_color(UI_COLOR_PRIMARY));
    lv_style_set_bg_img_src(&s_styles[UI_STYLE_CHECKBOX_BOX_CHECKED], LV_SYMBOL_OK);
    lv_style_set_text_color(&s_styles[UI_STYLE_CHECKBOX_BOX_CHECKED], ui_theme_color(UI_COLOR_PRIMARY_INK));

    lv_style_set_bg_opa(&s_styles[UI_STYLE_ARC_MAIN], LV_OPA_TRANSP);
    lv_style_set_arc_color(&s_styles[UI_STYLE_ARC_MAIN], ui_theme_color(UI_COLOR_SURFACE_2));
    lv_style_set_arc_width(&s_styles[UI_STYLE_ARC_MAIN], 8);
    lv_style_set_arc_rounded(&s_styles[UI_STYLE_ARC_MAIN], true);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_ARC_INDICATOR], LV_OPA_TRANSP);
    lv_style_set_arc_color(&s_styles[UI_STYLE_ARC_INDICATOR], ui_theme_color(UI_COLOR_PRIMARY));
    lv_style_set_arc_width(&s_styles[UI_STYLE_ARC_INDICATOR], 8);
    lv_style_set_arc_rounded(&s_styles[UI_STYLE_ARC_INDICATOR], true);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_ARC_KNOB], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_ARC_KNOB], ui_theme_color(UI_COLOR_TEXT));
    lv_style_set_radius(&s_styles[UI_STYLE_ARC_KNOB], LV_RADIUS_CIRCLE);
    lv_style_set_pad_all(&s_styles[UI_STYLE_ARC_KNOB], 4);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_TEXTAREA], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_TEXTAREA], ui_theme_color(UI_COLOR_SURFACE_2));
    lv_style_set_border_width(&s_styles[UI_STYLE_TEXTAREA], 1);
    lv_style_set_border_color(&s_styles[UI_STYLE_TEXTAREA], ui_theme_color(UI_COLOR_LINE));
    lv_style_set_radius(&s_styles[UI_STYLE_TEXTAREA], 8);
    lv_style_set_pad_all(&s_styles[UI_STYLE_TEXTAREA], 8);
    lv_style_set_text_font(&s_styles[UI_STYLE_TEXTAREA], s_fonts.p_body);
    lv_style_set_text_color(&s_styles[UI_STYLE_TEXTAREA], ui_theme_color(UI_COLOR_TEXT));

    lv_style_set_text_font(&s_styles[UI_STYLE_TEXTAREA_PLACEHOLDER], s_fonts.p_body);
    lv_style_set_text_color(&s_styles[UI_STYLE_TEXTAREA_PLACEHOLDER], ui_theme_color(UI_COLOR_MUTED));

    lv_style_set_bg_opa(&s_styles[UI_STYLE_DROPDOWN], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_DROPDOWN], ui_theme_color(UI_COLOR_SURFACE_2));
    lv_style_set_border_width(&s_styles[UI_STYLE_DROPDOWN], 1);
    lv_style_set_border_color(&s_styles[UI_STYLE_DROPDOWN], ui_theme_color(UI_COLOR_LINE));
    lv_style_set_radius(&s_styles[UI_STYLE_DROPDOWN], 8);
    lv_style_set_pad_all(&s_styles[UI_STYLE_DROPDOWN], 8);
    lv_style_set_text_font(&s_styles[UI_STYLE_DROPDOWN], s_fonts.p_body);
    lv_style_set_text_color(&s_styles[UI_STYLE_DROPDOWN], ui_theme_color(UI_COLOR_TEXT));

    lv_style_set_bg_opa(&s_styles[UI_STYLE_DROPDOWN_LIST], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_DROPDOWN_LIST], ui_theme_color(UI_COLOR_SURFACE));
    lv_style_set_border_width(&s_styles[UI_STYLE_DROPDOWN_LIST], 1);
    lv_style_set_border_color(&s_styles[UI_STYLE_DROPDOWN_LIST], ui_theme_color(UI_COLOR_LINE));
    lv_style_set_radius(&s_styles[UI_STYLE_DROPDOWN_LIST], 8);
    lv_style_set_pad_all(&s_styles[UI_STYLE_DROPDOWN_LIST], 4);
    lv_style_set_text_font(&s_styles[UI_STYLE_DROPDOWN_LIST], s_fonts.p_body);
    lv_style_set_text_color(&s_styles[UI_STYLE_DROPDOWN_LIST], ui_theme_color(UI_COLOR_TEXT));

    lv_style_set_bg_opa(&s_styles[UI_STYLE_DROPDOWN_SELECTED], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_DROPDOWN_SELECTED], ui_theme_color(UI_COLOR_PRIMARY));
    lv_style_set_text_color(&s_styles[UI_STYLE_DROPDOWN_SELECTED], ui_theme_color(UI_COLOR_PRIMARY_INK));
    lv_style_set_radius(&s_styles[UI_STYLE_DROPDOWN_SELECTED], 4);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_LIST], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_LIST], ui_theme_color(UI_COLOR_SURFACE_2));
    lv_style_set_border_width(&s_styles[UI_STYLE_LIST], 1);
    lv_style_set_border_color(&s_styles[UI_STYLE_LIST], ui_theme_color(UI_COLOR_LINE));
    lv_style_set_radius(&s_styles[UI_STYLE_LIST], 8);
    lv_style_set_pad_all(&s_styles[UI_STYLE_LIST], 4);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_LIST_ITEM], LV_OPA_TRANSP);
    lv_style_set_border_width(&s_styles[UI_STYLE_LIST_ITEM], 0);
    lv_style_set_radius(&s_styles[UI_STYLE_LIST_ITEM], 4);
    lv_style_set_pad_all(&s_styles[UI_STYLE_LIST_ITEM], 8);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_LIST_ITEM_PRESSED], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_LIST_ITEM_PRESSED], ui_theme_color(UI_COLOR_SURFACE));
    lv_style_set_radius(&s_styles[UI_STYLE_LIST_ITEM_PRESSED], 4);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_LED], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_LED], ui_theme_color(UI_COLOR_LINE));
    lv_style_set_border_width(&s_styles[UI_STYLE_LED], 0);
    lv_style_set_radius(&s_styles[UI_STYLE_LED], LV_RADIUS_CIRCLE);
    lv_style_set_pad_all(&s_styles[UI_STYLE_LED], 0);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_LED_ON], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_LED_ON], ui_theme_color(UI_COLOR_SUCCESS));
    lv_style_set_border_width(&s_styles[UI_STYLE_LED_ON], 0);
    lv_style_set_radius(&s_styles[UI_STYLE_LED_ON], LV_RADIUS_CIRCLE);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_ROLLER], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_ROLLER], ui_theme_color(UI_COLOR_SURFACE_2));
    lv_style_set_border_width(&s_styles[UI_STYLE_ROLLER], 1);
    lv_style_set_border_color(&s_styles[UI_STYLE_ROLLER], ui_theme_color(UI_COLOR_LINE));
    lv_style_set_radius(&s_styles[UI_STYLE_ROLLER], 8);
    lv_style_set_pad_all(&s_styles[UI_STYLE_ROLLER], 8);
    lv_style_set_text_font(&s_styles[UI_STYLE_ROLLER], s_fonts.p_body);
    lv_style_set_text_color(&s_styles[UI_STYLE_ROLLER], ui_theme_color(UI_COLOR_TEXT));
    lv_style_set_text_align(&s_styles[UI_STYLE_ROLLER], LV_TEXT_ALIGN_CENTER);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_ROLLER_SELECTED], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_ROLLER_SELECTED], ui_theme_color(UI_COLOR_PRIMARY));
    lv_style_set_text_color(&s_styles[UI_STYLE_ROLLER_SELECTED], ui_theme_color(UI_COLOR_PRIMARY_INK));

    lv_style_set_bg_opa(&s_styles[UI_STYLE_SPINBOX], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_SPINBOX], ui_theme_color(UI_COLOR_SURFACE_2));
    lv_style_set_border_width(&s_styles[UI_STYLE_SPINBOX], 1);
    lv_style_set_border_color(&s_styles[UI_STYLE_SPINBOX], ui_theme_color(UI_COLOR_LINE));
    lv_style_set_radius(&s_styles[UI_STYLE_SPINBOX], 8);
    lv_style_set_pad_all(&s_styles[UI_STYLE_SPINBOX], 8);
    lv_style_set_text_font(&s_styles[UI_STYLE_SPINBOX], s_fonts.p_body);
    lv_style_set_text_color(&s_styles[UI_STYLE_SPINBOX], ui_theme_color(UI_COLOR_TEXT));

    lv_style_set_bg_opa(&s_styles[UI_STYLE_SPINBOX_CURSOR], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_SPINBOX_CURSOR], ui_theme_color(UI_COLOR_PRIMARY));

    lv_style_set_bg_opa(&s_styles[UI_STYLE_TABLE], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_TABLE], ui_theme_color(UI_COLOR_SURFACE_2));
    lv_style_set_border_width(&s_styles[UI_STYLE_TABLE], 1);
    lv_style_set_border_color(&s_styles[UI_STYLE_TABLE], ui_theme_color(UI_COLOR_LINE));
    lv_style_set_radius(&s_styles[UI_STYLE_TABLE], 8);
    lv_style_set_pad_all(&s_styles[UI_STYLE_TABLE], 0);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_TABLE_CELL], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_TABLE_CELL], ui_theme_color(UI_COLOR_SURFACE));
    lv_style_set_border_width(&s_styles[UI_STYLE_TABLE_CELL], 1);
    lv_style_set_border_color(&s_styles[UI_STYLE_TABLE_CELL], ui_theme_color(UI_COLOR_LINE));
    lv_style_set_border_side(&s_styles[UI_STYLE_TABLE_CELL],
                             LV_BORDER_SIDE_BOTTOM | LV_BORDER_SIDE_TOP);
    lv_style_set_pad_all(&s_styles[UI_STYLE_TABLE_CELL], 4);
    lv_style_set_text_font(&s_styles[UI_STYLE_TABLE_CELL], s_fonts.p_body);
    lv_style_set_text_color(&s_styles[UI_STYLE_TABLE_CELL], ui_theme_color(UI_COLOR_TEXT));

    lv_style_set_bg_opa(&s_styles[UI_STYLE_CHART], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_CHART], ui_theme_color(UI_COLOR_SURFACE_2));
    lv_style_set_border_width(&s_styles[UI_STYLE_CHART], 1);
    lv_style_set_border_color(&s_styles[UI_STYLE_CHART], ui_theme_color(UI_COLOR_LINE));
    lv_style_set_radius(&s_styles[UI_STYLE_CHART], 8);
    lv_style_set_pad_all(&s_styles[UI_STYLE_CHART], 8);
    lv_style_set_text_font(&s_styles[UI_STYLE_CHART], s_fonts.p_small);
    lv_style_set_text_color(&s_styles[UI_STYLE_CHART], ui_theme_color(UI_COLOR_MUTED));
    lv_style_set_line_color(&s_styles[UI_STYLE_CHART], ui_theme_color(UI_COLOR_LINE));
    lv_style_set_line_width(&s_styles[UI_STYLE_CHART], 1);

    lv_style_set_line_width(&s_styles[UI_STYLE_CHART_SERIES], 2);
    lv_style_set_radius(&s_styles[UI_STYLE_CHART_SERIES], 3);
    lv_style_set_pad_column(&s_styles[UI_STYLE_CHART_SERIES], 2);

    lv_style_set_line_width(&s_styles[UI_STYLE_CHART_TICKS], 1);
    lv_style_set_line_color(&s_styles[UI_STYLE_CHART_TICKS], ui_theme_color(UI_COLOR_LINE));
    lv_style_set_pad_all(&s_styles[UI_STYLE_CHART_TICKS], 2);
    lv_style_set_text_font(&s_styles[UI_STYLE_CHART_TICKS], s_fonts.p_small);
    lv_style_set_text_color(&s_styles[UI_STYLE_CHART_TICKS], ui_theme_color(UI_COLOR_MUTED));

    lv_style_set_bg_opa(&s_styles[UI_STYLE_KEYBOARD], LV_OPA_TRANSP);
    lv_style_set_border_width(&s_styles[UI_STYLE_KEYBOARD], 0);
    lv_style_set_pad_all(&s_styles[UI_STYLE_KEYBOARD], 4);
    lv_style_set_radius(&s_styles[UI_STYLE_KEYBOARD], 8);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_KEYBOARD_BTN], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_KEYBOARD_BTN], ui_theme_color(UI_COLOR_SURFACE_2));
    lv_style_set_border_width(&s_styles[UI_STYLE_KEYBOARD_BTN], 1);
    lv_style_set_border_color(&s_styles[UI_STYLE_KEYBOARD_BTN], ui_theme_color(UI_COLOR_LINE));
    lv_style_set_radius(&s_styles[UI_STYLE_KEYBOARD_BTN], 4);
    lv_style_set_text_font(&s_styles[UI_STYLE_KEYBOARD_BTN], s_fonts.p_body);
    lv_style_set_text_color(&s_styles[UI_STYLE_KEYBOARD_BTN], ui_theme_color(UI_COLOR_TEXT));

    lv_style_set_bg_opa(&s_styles[UI_STYLE_KEYBOARD_BTN_PRESSED], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_KEYBOARD_BTN_PRESSED], ui_theme_color(UI_COLOR_SURFACE));

    lv_style_set_bg_opa(&s_styles[UI_STYLE_BADGE_NEUTRAL], LV_OPA_TRANSP);
    lv_style_set_border_width(&s_styles[UI_STYLE_BADGE_NEUTRAL], 1);
    lv_style_set_border_color(&s_styles[UI_STYLE_BADGE_NEUTRAL], ui_theme_color(UI_COLOR_LINE));
    lv_style_set_radius(&s_styles[UI_STYLE_BADGE_NEUTRAL], LV_RADIUS_CIRCLE);
    lv_style_set_pad_all(&s_styles[UI_STYLE_BADGE_NEUTRAL], 4);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_BADGE_INFO], LV_OPA_TRANSP);
    lv_style_set_border_width(&s_styles[UI_STYLE_BADGE_INFO], 1);
    lv_style_set_border_color(&s_styles[UI_STYLE_BADGE_INFO], ui_theme_color(UI_COLOR_ACCENT));
    lv_style_set_radius(&s_styles[UI_STYLE_BADGE_INFO], LV_RADIUS_CIRCLE);
    lv_style_set_pad_all(&s_styles[UI_STYLE_BADGE_INFO], 4);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_BADGE_WARNING], LV_OPA_TRANSP);
    lv_style_set_border_width(&s_styles[UI_STYLE_BADGE_WARNING], 1);
    lv_style_set_border_color(&s_styles[UI_STYLE_BADGE_WARNING], ui_theme_color(UI_COLOR_WARNING));
    lv_style_set_radius(&s_styles[UI_STYLE_BADGE_WARNING], LV_RADIUS_CIRCLE);
    lv_style_set_pad_all(&s_styles[UI_STYLE_BADGE_WARNING], 4);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_BADGE_DANGER], LV_OPA_TRANSP);
    lv_style_set_border_width(&s_styles[UI_STYLE_BADGE_DANGER], 1);
    lv_style_set_border_color(&s_styles[UI_STYLE_BADGE_DANGER], ui_theme_color(UI_COLOR_DANGER));
    lv_style_set_radius(&s_styles[UI_STYLE_BADGE_DANGER], LV_RADIUS_CIRCLE);
    lv_style_set_pad_all(&s_styles[UI_STYLE_BADGE_DANGER], 4);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_BANNER_NEUTRAL], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_BANNER_NEUTRAL], ui_theme_color(UI_COLOR_SURFACE_2));
    lv_style_set_border_width(&s_styles[UI_STYLE_BANNER_NEUTRAL], 1);
    lv_style_set_border_color(&s_styles[UI_STYLE_BANNER_NEUTRAL], ui_theme_color(UI_COLOR_LINE));
    lv_style_set_radius(&s_styles[UI_STYLE_BANNER_NEUTRAL], 8);
    lv_style_set_pad_all(&s_styles[UI_STYLE_BANNER_NEUTRAL], 8);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_BANNER_INFO], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_BANNER_INFO], ui_theme_color(UI_COLOR_SURFACE_2));
    lv_style_set_border_width(&s_styles[UI_STYLE_BANNER_INFO], 1);
    lv_style_set_border_color(&s_styles[UI_STYLE_BANNER_INFO], ui_theme_color(UI_COLOR_ACCENT));
    lv_style_set_radius(&s_styles[UI_STYLE_BANNER_INFO], 8);
    lv_style_set_pad_all(&s_styles[UI_STYLE_BANNER_INFO], 8);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_BANNER_WARNING], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_BANNER_WARNING], ui_theme_color(UI_COLOR_SURFACE_2));
    lv_style_set_border_width(&s_styles[UI_STYLE_BANNER_WARNING], 1);
    lv_style_set_border_color(&s_styles[UI_STYLE_BANNER_WARNING], ui_theme_color(UI_COLOR_WARNING));
    lv_style_set_radius(&s_styles[UI_STYLE_BANNER_WARNING], 8);
    lv_style_set_pad_all(&s_styles[UI_STYLE_BANNER_WARNING], 8);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_BANNER_DANGER], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_BANNER_DANGER], ui_theme_color(UI_COLOR_SURFACE_2));
    lv_style_set_border_width(&s_styles[UI_STYLE_BANNER_DANGER], 1);
    lv_style_set_border_color(&s_styles[UI_STYLE_BANNER_DANGER], ui_theme_color(UI_COLOR_DANGER));
    lv_style_set_radius(&s_styles[UI_STYLE_BANNER_DANGER], 8);
    lv_style_set_pad_all(&s_styles[UI_STYLE_BANNER_DANGER], 8);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_SEGMENTED], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_SEGMENTED], ui_theme_color(UI_COLOR_SURFACE_2));
    lv_style_set_border_width(&s_styles[UI_STYLE_SEGMENTED], 1);
    lv_style_set_border_color(&s_styles[UI_STYLE_SEGMENTED], ui_theme_color(UI_COLOR_LINE));
    lv_style_set_radius(&s_styles[UI_STYLE_SEGMENTED], 8);
    lv_style_set_pad_all(&s_styles[UI_STYLE_SEGMENTED], 4);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_SEGMENTED_ITEM], LV_OPA_TRANSP);
    lv_style_set_border_width(&s_styles[UI_STYLE_SEGMENTED_ITEM], 0);
    lv_style_set_radius(&s_styles[UI_STYLE_SEGMENTED_ITEM], 6);
    lv_style_set_pad_all(&s_styles[UI_STYLE_SEGMENTED_ITEM], 8);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_SEGMENTED_ITEM_CHECKED], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_SEGMENTED_ITEM_CHECKED], ui_theme_color(UI_COLOR_PRIMARY));
    lv_style_set_border_width(&s_styles[UI_STYLE_SEGMENTED_ITEM_CHECKED], 1);
    lv_style_set_border_color(&s_styles[UI_STYLE_SEGMENTED_ITEM_CHECKED], ui_theme_color(UI_COLOR_PRIMARY));
    lv_style_set_radius(&s_styles[UI_STYLE_SEGMENTED_ITEM_CHECKED], 6);

    lv_style_set_bg_opa(&s_styles[UI_STYLE_DIVIDER], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_DIVIDER], ui_theme_color(UI_COLOR_LINE));
    lv_style_set_border_width(&s_styles[UI_STYLE_DIVIDER], 0);
    lv_style_set_radius(&s_styles[UI_STYLE_DIVIDER], 0);
    lv_style_set_pad_all(&s_styles[UI_STYLE_DIVIDER], 0);
    lv_style_set_bg_opa(&s_styles[UI_STYLE_SCREEN], LV_OPA_COVER);
    lv_style_set_bg_color(&s_styles[UI_STYLE_SCREEN], ui_theme_color(UI_COLOR_BG));
    lv_style_set_border_width(&s_styles[UI_STYLE_SCREEN], 0);
    lv_style_set_radius(&s_styles[UI_STYLE_SCREEN], 0);
    lv_style_set_pad_all(&s_styles[UI_STYLE_SCREEN], 12);
}

err_t ui_theme_init(ui_theme_mode_t mode, const ui_theme_fonts_t *p_fonts)
{
    if (p_fonts == NULL || p_fonts->p_small == NULL || p_fonts->p_body == NULL ||
        p_fonts->p_title == NULL || p_fonts->p_large == NULL) {
        return ERR_NULL_PTR;
    }
    if (mode != UI_THEME_DARK && mode != UI_THEME_LIGHT) {
        return ERR_INVALID_PARAM;
    }

    ui_theme_init_styles();
    s_fonts = *p_fonts;
    s_mode = mode;
    s_ready = true;
    ui_theme_apply_styles();
    lv_obj_report_style_change(NULL);
    return ERR_OK;
}

err_t ui_theme_set_mode(ui_theme_mode_t mode)
{
    if (!s_ready) {
        return ERR_NOT_INIT;
    }
    if (mode != UI_THEME_DARK && mode != UI_THEME_LIGHT) {
        return ERR_INVALID_PARAM;
    }
    if (s_mode == mode) {
        return ERR_OK;
    }

    s_mode = mode;
    ui_theme_apply_styles();
    lv_obj_report_style_change(NULL);
    return ERR_OK;
}

ui_theme_mode_t ui_theme_get_mode(void)
{
    return s_mode;
}

bool ui_theme_is_ready(void)
{
    return s_ready;
}

lv_style_t *ui_theme_style(ui_style_id_t id)
{
    if (id < 0 || id >= UI_STYLE_COUNT) {
        return NULL;
    }
    return &s_styles[id];
}

lv_color_t ui_theme_color(ui_color_id_t id)
{
    if (id < 0 || id >= UI_COLOR_COUNT) {
        return lv_color_hex(0x000000U);
    }
    return lv_color_hex(s_palette[s_mode][id]);
}
