#include <stdio.h>
#include "ui_ep_test.h"
#include "ui_kit.h"

#define EP_PAGE_COUNT 8U

static ui_comp_button_t s_prev;
static ui_comp_button_t s_next;
static lv_obj_t *s_content;
static lv_obj_t *s_status;
static uint32_t s_page;
static uint32_t s_events;

volatile uint32_t g_ep_page = 0U;
volatile uint32_t g_ep_events = 0U;
static ui_comp_keyboard_t s_form_kb;
static ui_comp_textarea_t *s_form_otp_input;
static ui_comp_textarea_t *s_form_tag_input;

static const char *const s_items[] = {"One", "Two", "Three"};
static const char *const s_page_names[] = {"Basic", "Form A", "Form B",
                                           "Date A", "Date B", "Data",
                                           "Data/Nav", "Overlay"};
static const ui_comp_tree_item_t s_tree_items[] = {
    {"Root", -1},
    {"Child A", 0},
    {"Child B", 0},
};
static const ui_comp_description_item_t s_desc_items[] = {
    {"Name", "Demo"},
    {"State", "Ready"},
};
static const ui_comp_timeline_item_t s_timeline_items[] = {
    {"09:00", "Start", "boot"},
    {"09:05", "Ready", "done"},
};

static void ep_note(const char *p_name)
{
    s_events++;
    g_ep_events = s_events;
    if (s_status != NULL) {
        lv_label_set_text_fmt(s_status, "%lu/%u %s E:%lu",
                              (unsigned long)(s_page + 1U), (unsigned)EP_PAGE_COUNT,
                              s_page_names[s_page], (unsigned long)s_events);
    }
    printf("EP: %s\r\n", p_name);
}

#define EP_CB_VOID(type, name) \
    static void name(type *p, void *p_ctx) { (void)p; (void)p_ctx; ep_note(#name); }
#define EP_CB_INDEX(type, name) \
    static void name(type *p, uint32_t v, void *p_ctx) { (void)p; (void)v; (void)p_ctx; ep_note(#name); }
#define EP_CB_I32(type, name) \
    static void name(type *p, int32_t v, void *p_ctx) { (void)p; (void)v; (void)p_ctx; ep_note(#name); }
#define EP_CB_BOOL(type, name) \
    static void name(type *p, bool v, void *p_ctx) { (void)p; (void)v; (void)p_ctx; ep_note(#name); }
#define EP_CB_TEXT(type, name) \
    static void name(type *p, const char *p_text, void *p_ctx) { (void)p; (void)p_text; (void)p_ctx; ep_note(#name); }
#define EP_CB_U32(type, name) \
    static void name(type *p, uint32_t v, void *p_ctx) { (void)p; (void)v; (void)p_ctx; ep_note(#name); }
#define EP_CB_TRANSFER(type, name) \
    static void name(type *p, uint32_t v, bool moved, void *p_ctx) { (void)p; (void)v; (void)moved; (void)p_ctx; ep_note(#name); }

EP_CB_VOID(ui_comp_link_t, ep_cb_link)
EP_CB_VOID(ui_comp_radio_t, ep_cb_radio)
EP_CB_I32(ui_comp_rate_t, ep_cb_rate)
EP_CB_VOID(ui_comp_input_otp_t, ep_cb_input_otp)
EP_CB_TEXT(ui_comp_input_tag_t, ep_cb_input_tag)
EP_CB_TEXT(ui_comp_autocomplete_t, ep_cb_autocomplete)
EP_CB_TRANSFER(ui_comp_transfer_t, ep_cb_transfer)
EP_CB_INDEX(ui_comp_tree_t, ep_cb_tree)
EP_CB_I32(ui_comp_tree_select_t, ep_cb_tree_select)
EP_CB_INDEX(ui_comp_tabs_t, ep_cb_tabs)
EP_CB_BOOL(ui_comp_collapse_t, ep_cb_collapse)
EP_CB_INDEX(ui_comp_pagination_t, ep_cb_pagination)
EP_CB_BOOL(ui_comp_popconfirm_t, ep_cb_popconfirm)
EP_CB_INDEX(ui_comp_carousel_t, ep_cb_carousel)
EP_CB_INDEX(ui_comp_tour_t, ep_cb_tour)
EP_CB_VOID(ui_comp_backtop_t, ep_cb_backtop)
EP_CB_INDEX(ui_comp_anchor_t, ep_cb_anchor)
EP_CB_INDEX(ui_comp_breadcrumb_t, ep_cb_breadcrumb)
EP_CB_INDEX(ui_comp_steps_t, ep_cb_steps)
EP_CB_VOID(ui_comp_infinite_scroll_t, ep_cb_infinite)
EP_CB_INDEX(ui_comp_menu_t, ep_cb_menu)
EP_CB_VOID(ui_comp_dropdown_t, ep_cb_dropdown)

static void ep_cb_color(ui_comp_color_picker_panel_t *p_panel, uint32_t rgb,
                         void *p_ctx)
{
    (void)p_panel;
    (void)rgb;
    (void)p_ctx;
    ep_note("ep_cb_color");
}

static void ep_cb_date(ui_comp_date_picker_panel_t *p_panel, uint32_t year,
                       uint32_t month, uint32_t day, void *p_ctx)
{
    (void)p_panel;
    (void)year;
    (void)month;
    (void)day;
    (void)p_ctx;
    ep_note("ep_cb_date");
}

static void ep_cb_time(ui_comp_time_picker_t *p_picker, uint32_t hour,
                       uint32_t minute, void *p_ctx)
{
    (void)p_picker;
    (void)hour;
    (void)minute;
    (void)p_ctx;
    ep_note("ep_cb_time");
}

static void ep_cb_datetime(ui_comp_datetime_picker_t *p_picker, uint32_t year,
                           uint32_t month, uint32_t day, uint32_t hour,
                           uint32_t minute, void *p_ctx)
{
    (void)p_picker;
    (void)year;
    (void)month;
    (void)day;
    (void)hour;
    (void)minute;
    (void)p_ctx;
    ep_note("ep_cb_datetime");
}

static void ep_cb_calendar(ui_comp_calendar_t *p_calendar,
                           const lv_calendar_date_t *p_date, void *p_ctx)
{
    (void)p_calendar;
    (void)p_date;
    (void)p_ctx;
    ep_note("ep_cb_calendar");
}

static void ep_kb_otp_cb(ui_comp_button_t *p_button, void *p_ctx)
{
    (void)p_button;
    (void)p_ctx;
    ui_comp_keyboard_set_textarea(&s_form_kb, s_form_otp_input);
}

static void ep_kb_tag_cb(ui_comp_button_t *p_button, void *p_ctx)
{
    (void)p_button;
    (void)p_ctx;
    ui_comp_keyboard_set_textarea(&s_form_kb, s_form_tag_input);
}

static void ep_label(lv_obj_t *p_parent, const char *p_text)
{
    lv_obj_t *p_label = lv_label_create(p_parent);

    if (p_label == NULL) {
        return;
    }
    lv_obj_remove_style_all(p_label);
    lv_obj_add_style(p_label, ui_theme_style(UI_STYLE_LABEL_SMALL_MUTED),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(p_label, p_text);
}

static void ep_build_basic(lv_obj_t *p_parent)
{
    static ui_comp_text_t s_text;
    static ui_comp_typography_t s_typography;
    static ui_comp_link_t s_link;
    static ui_comp_icon_t s_icon;
    static ui_comp_divider_t s_divider;
    static ui_comp_space_t s_space;
    static ui_comp_container_t s_container;
    static ui_comp_layout_t s_layout;
    static ui_comp_scrollbar_t s_scrollbar;
    static ui_comp_splitter_t s_splitter;

    ep_label(p_parent, "Text");
    ep_label(p_parent, "Typography");
    ep_label(p_parent, "Link");
    ep_label(p_parent, "Icon");
    ep_label(p_parent, "Divider");
    ep_label(p_parent, "Space");
    ep_label(p_parent, "Container");
    ep_label(p_parent, "Layout");
    ep_label(p_parent, "Scrollbar");
    ep_label(p_parent, "Splitter");

    (void)ui_comp_text_init(&s_text, p_parent, &(ui_comp_text_cfg_t){.p_text = "Text component"});
    (void)ui_comp_typography_init(&s_typography, p_parent,
                                  &(ui_comp_typography_cfg_t){.p_text = "Typography", .level = UI_COMP_TYPOGRAPHY_H2});
    (void)ui_comp_link_init(&s_link, p_parent,
                            &(ui_comp_link_cfg_t){.p_text = "Link", .cb = ep_cb_link});
    (void)ui_comp_icon_init(&s_icon, p_parent,
                            &(ui_comp_icon_cfg_t){.p_symbol = LV_SYMBOL_OK});
    (void)ui_comp_divider_init(&s_divider, p_parent,
                               &(ui_comp_divider_cfg_t){.p_text = "Section"});
    (void)ui_comp_space_init(&s_space, p_parent,
                             &(ui_comp_space_cfg_t){.vertical = false, .gap = 8});
    (void)ui_comp_container_init(&s_container, p_parent,
                                 &(ui_comp_container_cfg_t){.p_header = "Container", .p_footer = "Footer"});
    (void)ui_comp_layout_init(&s_layout, p_parent,
                              &(ui_comp_layout_cfg_t){.cells = 2U, .gap = 8});
    (void)ui_comp_scrollbar_init(&s_scrollbar, p_parent,
                                 &(ui_comp_scrollbar_cfg_t){.vertical = true, .min = 0, .max = 100, .value = 20});
    (void)ui_comp_splitter_init(&s_splitter, p_parent,
                                &(ui_comp_splitter_cfg_t){.vertical = false, .ratio = 500});
}

static void ep_build_form_a(lv_obj_t *p_parent)
{
    static ui_comp_form_t s_form;
    static ui_comp_form_item_t s_form_item;
    static ui_comp_radio_t s_radio;
    static ui_comp_rate_t s_rate;
    static ui_comp_input_otp_t s_input_otp;
    static ui_comp_input_tag_t s_input_tag;
    static ui_comp_button_t s_kb_otp;
    static ui_comp_button_t s_kb_tag;
    ui_comp_button_cfg_t button_cfg = {0};
    ui_comp_keyboard_cfg_t keyboard_cfg = {0};

    (void)ui_comp_form_init(&s_form, p_parent, &(ui_comp_form_cfg_t){.gap = 8});
    ep_label(p_parent, "Form item");
    (void)ui_comp_form_item_init(&s_form_item, p_parent,
                                 &(ui_comp_form_item_cfg_t){.p_label = "Field"});
    ep_label(p_parent, "Radio");
    (void)ui_comp_radio_init(&s_radio, p_parent,
                             &(ui_comp_radio_cfg_t){.p_text = "Radio", .cb = ep_cb_radio});
    ep_label(p_parent, "Rate");
    (void)ui_comp_rate_init(&s_rate, p_parent,
                            &(ui_comp_rate_cfg_t){.value = 3, .max = 5, .cb = ep_cb_rate});
    ep_label(p_parent, "InputOTP");
    (void)ui_comp_input_otp_init(&s_input_otp, p_parent,
                                 &(ui_comp_input_otp_cfg_t){.p_value = "", .length = 6U, .cb = ep_cb_input_otp});
    ep_label(p_parent, "InputTag");
    (void)ui_comp_input_tag_init(&s_input_tag, p_parent,
                                 &(ui_comp_input_tag_cfg_t){.pp_tags = s_items, .count = 2U, .cb = ep_cb_input_tag});

    s_form_otp_input = &s_input_otp.input;
    s_form_tag_input = &s_input_tag.input;
    ep_label(p_parent, "Keyboard: OTP / TAG");
    button_cfg.p_text = "KB OTP";
    button_cfg.variant = UI_COMP_BUTTON_SECONDARY;
    button_cfg.width = 100;
    button_cfg.height = 36;
    button_cfg.cb = ep_kb_otp_cb;
    (void)ui_comp_button_init(&s_kb_otp, p_parent, &button_cfg);
    button_cfg.p_text = "KB TAG";
    button_cfg.cb = ep_kb_tag_cb;
    (void)ui_comp_button_init(&s_kb_tag, p_parent, &button_cfg);
    keyboard_cfg.width = 296;
    keyboard_cfg.height = 150;
    keyboard_cfg.mode = LV_KEYBOARD_MODE_TEXT_LOWER;
    keyboard_cfg.p_textarea = s_form_otp_input;
    (void)ui_comp_keyboard_init(&s_form_kb, p_parent, &keyboard_cfg);
}

static void ep_build_form_b(lv_obj_t *p_parent)
{
    static ui_comp_autocomplete_t s_autocomplete;
    static ui_comp_mention_t s_mention;
    static ui_comp_cascader_t s_cascader;
    static ui_comp_transfer_t s_transfer;

    ep_label(p_parent, "Autocomplete");
    (void)ui_comp_autocomplete_init(&s_autocomplete, p_parent,
                                    &(ui_comp_autocomplete_cfg_t){.p_candidates = "One\nTwo\nThree", .cb = ep_cb_autocomplete});
    ep_label(p_parent, "Mention");
    (void)ui_comp_mention_init(&s_mention, p_parent,
                               &(ui_comp_mention_cfg_t){.p_candidates = "One\nTwo\nThree", .cb = ep_cb_autocomplete});
    ep_label(p_parent, "Cascader");
    (void)ui_comp_cascader_init(&s_cascader, p_parent,
                                &(ui_comp_cascader_cfg_t){.p_options = "A / B\nA / C", .cb = ep_cb_dropdown});
    ep_label(p_parent, "Transfer");
    (void)ui_comp_transfer_init(&s_transfer, p_parent,
                               &(ui_comp_transfer_cfg_t){.pp_items = s_items, .count = 3U, .cb = ep_cb_transfer});
}

static void ep_build_date_a(lv_obj_t *p_parent)
{
    static ui_comp_color_picker_panel_t s_color_panel;
    static ui_comp_color_picker_t s_color;
    static ui_comp_date_picker_panel_t s_date_panel;
    static ui_comp_date_picker_t s_date;

    ep_label(p_parent, "ColorPickerPanel");
    (void)ui_comp_color_picker_panel_init(&s_color_panel, p_parent,
                                          &(ui_comp_color_picker_panel_cfg_t){.rgb = 0x336699U, .cb = ep_cb_color});
    ep_label(p_parent, "ColorPicker");
    (void)ui_comp_color_picker_init(&s_color, p_parent,
                                    &(ui_comp_color_picker_cfg_t){.rgb = 0x336699U, .cb = ep_cb_color});
    ep_label(p_parent, "DatePickerPanel");
    (void)ui_comp_date_picker_panel_init(&s_date_panel, p_parent,
                                         &(ui_comp_date_picker_panel_cfg_t){.year = 2026U, .month = 12U, .day = 17U, .cb = ep_cb_date});
    ep_label(p_parent, "DatePicker");
    (void)ui_comp_date_picker_init(&s_date, p_parent,
                                   &(ui_comp_date_picker_cfg_t){.year = 2026U, .month = 12U, .day = 17U, .cb = ep_cb_date});
}

static void ep_build_date_b(lv_obj_t *p_parent)
{
    static ui_comp_time_picker_t s_time;
    static ui_comp_time_select_t s_time_select;
    static ui_comp_datetime_picker_t s_datetime;
    static ui_comp_calendar_t s_calendar;

    ep_label(p_parent, "TimePicker");
    (void)ui_comp_time_picker_init(&s_time, p_parent,
                                   &(ui_comp_time_picker_cfg_t){.hour = 12U, .minute = 30U, .cb = ep_cb_time});
    ep_label(p_parent, "TimeSelect");
    (void)ui_comp_time_select_init(&s_time_select, p_parent,
                                   &(ui_comp_time_select_cfg_t){.p_options = "08:00\n09:00\n10:00", .cb = ep_cb_dropdown});
    ep_label(p_parent, "DateTimePicker");
    (void)ui_comp_datetime_picker_init(&s_datetime, p_parent,
                                       &(ui_comp_datetime_picker_cfg_t){.year = 2026U, .month = 12U, .day = 17U, .hour = 12U, .minute = 30U, .cb = ep_cb_datetime});
    ep_label(p_parent, "Calendar");
    (void)ui_comp_calendar_init(&s_calendar, p_parent,
                                &(ui_comp_calendar_cfg_t){.year = 2026U, .month = 12U, .day = 17U, .cb = ep_cb_calendar});
}

static void ep_build_data(lv_obj_t *p_parent)
{
    static ui_comp_avatar_t s_avatar;
    static ui_comp_tag_t s_tag;
    static ui_comp_result_t s_result;
    static ui_comp_skeleton_t s_skeleton;
    static ui_comp_descriptions_t s_descriptions;
    static ui_comp_timeline_t s_timeline;
    static ui_comp_tree_t s_tree;
    static ui_comp_tree_select_t s_tree_select;
    static ui_comp_tabs_t s_tabs;
    static ui_comp_collapse_t s_collapse;

    ep_label(p_parent, "Avatar");
    (void)ui_comp_avatar_init(&s_avatar, p_parent,
                              &(ui_comp_avatar_cfg_t){.p_text = "A", .size = 40, .round = true});
    ep_label(p_parent, "Tag");
    (void)ui_comp_tag_init(&s_tag, p_parent,
                           &(ui_comp_tag_cfg_t){.p_text = "Tag", .severity = UI_COMP_TAG_INFO});
    ep_label(p_parent, "Result");
    (void)ui_comp_result_init(&s_result, p_parent,
                              &(ui_comp_result_cfg_t){.p_title = "Done", .p_description = "Result"});
    ep_label(p_parent, "Skeleton");
    (void)ui_comp_skeleton_init(&s_skeleton, p_parent,
                                &(ui_comp_skeleton_cfg_t){.rows = 3, .height = 12});
    ep_label(p_parent, "Descriptions");
    (void)ui_comp_descriptions_init(&s_descriptions, p_parent,
                                    &(ui_comp_descriptions_cfg_t){.p_items = s_desc_items, .count = 2U, .columns = 2U});
    ep_label(p_parent, "Timeline");
    (void)ui_comp_timeline_init(&s_timeline, p_parent,
                                &(ui_comp_timeline_cfg_t){.p_items = s_timeline_items, .count = 2U, .gap = 6});
    ep_label(p_parent, "Tree");
    (void)ui_comp_tree_init(&s_tree, p_parent,
                            &(ui_comp_tree_cfg_t){.p_items = s_tree_items, .count = 3U, .cb = ep_cb_tree});
    ep_label(p_parent, "TreeSelect");
    (void)ui_comp_tree_select_init(&s_tree_select, p_parent,
                                   &(ui_comp_tree_select_cfg_t){.p_items = s_tree_items, .count = 3U, .cb = ep_cb_tree_select});
    ep_label(p_parent, "Tabs");
    (void)ui_comp_tabs_init(&s_tabs, p_parent,
                            &(ui_comp_tabs_cfg_t){.pp_labels = s_items, .count = 3U, .cb = ep_cb_tabs});
    ep_label(p_parent, "Collapse");
    (void)ui_comp_collapse_init(&s_collapse, p_parent,
                                &(ui_comp_collapse_cfg_t){.p_title = "Collapse", .p_text = "Body", .expanded = true, .cb = ep_cb_collapse});
}

static void ep_show_tour(ui_comp_button_t *p_button, void *p_ctx)
{
    (void)p_button;
    ui_comp_tour_show((ui_comp_tour_t *)p_ctx);
}

static void ep_show_popover(ui_comp_button_t *p_button, void *p_ctx)
{
    (void)p_button;
    ui_comp_popover_show((ui_comp_popover_t *)p_ctx);
}

static void ep_show_popconfirm(ui_comp_button_t *p_button, void *p_ctx)
{
    (void)p_button;
    ui_comp_popconfirm_show((ui_comp_popconfirm_t *)p_ctx);
}

static void ep_show_notification(ui_comp_button_t *p_button, void *p_ctx)
{
    (void)p_button;
    ui_comp_notification_show((ui_comp_notification_t *)p_ctx);
}

static void ep_show_drawer(ui_comp_button_t *p_button, void *p_ctx)
{
    (void)p_button;
    ui_comp_drawer_show((ui_comp_drawer_t *)p_ctx);
}

static void ep_build_data_nav(lv_obj_t *p_parent)
{
    static ui_comp_carousel_t s_carousel;
    static ui_comp_infinite_scroll_t s_infinite;
    static ui_comp_tour_t s_tour;
    static ui_comp_affix_t s_affix;
    static ui_comp_steps_t s_steps;
    static ui_comp_backtop_t s_backtop;
    static ui_comp_anchor_t s_anchor;
    static ui_comp_breadcrumb_t s_breadcrumb;
    static ui_comp_pagination_t s_pagination;
    static ui_comp_watermark_t s_watermark;
    static ui_comp_button_t s_show_tour;
    static lv_obj_t *s_affix_label;
    static lv_obj_t *s_infinite_label;
    static ui_comp_button_cfg_t button_cfg;

    ep_label(p_parent, "Carousel");
    (void)ui_comp_carousel_init(&s_carousel, p_parent,
                                &(ui_comp_carousel_cfg_t){.pp_items = s_items, .count = 3U, .cb = ep_cb_carousel});
    ep_label(p_parent, "InfiniteScroll");
    (void)ui_comp_infinite_scroll_init(&s_infinite, p_parent,
                                       &(ui_comp_infinite_scroll_cfg_t){.height = 100, .cb = ep_cb_infinite});
    s_infinite_label = lv_label_create(s_infinite.p_root);
    if (s_infinite_label != NULL) {
        lv_obj_add_style(s_infinite_label, ui_theme_style(UI_STYLE_LABEL_BODY_MUTED),
                         LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_label_set_text(s_infinite_label, "Scroll me to bottom");
    }
    ep_label(p_parent, "Tour");
    (void)ui_comp_tour_init(&s_tour, p_parent,
                            &(ui_comp_tour_cfg_t){.pp_steps = s_items, .count = 3U, .cb = ep_cb_tour});
    button_cfg = (ui_comp_button_cfg_t){0};
    button_cfg.p_text = "SHOW TOUR";
    button_cfg.variant = UI_COMP_BUTTON_SECONDARY;
    button_cfg.width = 110;
    button_cfg.height = 36;
    button_cfg.cb = ep_show_tour;
    button_cfg.p_ctx = &s_tour;
    (void)ui_comp_button_init(&s_show_tour, p_parent, &button_cfg);

    ep_label(p_parent, "Affix");
    (void)ui_comp_affix_init(&s_affix, p_parent,
                             &(ui_comp_affix_cfg_t){.offset = 0});
    s_affix_label = lv_label_create(s_affix.p_root);
    if (s_affix_label != NULL) {
        lv_obj_add_style(s_affix_label, ui_theme_style(UI_STYLE_LABEL_SMALL_MUTED),
                         LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_label_set_text(s_affix_label, "AFFIX");
    }
    ep_label(p_parent, "Steps");
    (void)ui_comp_steps_init(&s_steps, p_parent,
                             &(ui_comp_steps_cfg_t){.pp_items = s_items, .count = 3U, .active = 1U, .cb = ep_cb_steps});
    ep_label(p_parent, "Backtop");
    (void)ui_comp_backtop_init(&s_backtop, p_parent,
                               &(ui_comp_backtop_cfg_t){.p_text = "TOP", .cb = ep_cb_backtop});
    ep_label(p_parent, "Anchor");
    (void)ui_comp_anchor_init(&s_anchor, p_parent,
                              &(ui_comp_anchor_cfg_t){.pp_items = s_items, .count = 3U, .cb = ep_cb_anchor});
    ep_label(p_parent, "Breadcrumb");
    (void)ui_comp_breadcrumb_init(&s_breadcrumb, p_parent,
                                  &(ui_comp_breadcrumb_cfg_t){.pp_items = s_items, .count = 3U, .cb = ep_cb_breadcrumb});
    ep_label(p_parent, "Pagination");
    (void)ui_comp_pagination_init(&s_pagination, p_parent,
                                  &(ui_comp_pagination_cfg_t){.total_pages = 5U, .current = 2U, .cb = ep_cb_pagination});
    ep_label(p_parent, "Watermark");
    (void)ui_comp_watermark_init(&s_watermark, p_parent,
                                 &(ui_comp_watermark_cfg_t){.p_text = "demo"});
}

static void ep_build_overlay(lv_obj_t *p_parent)
{
    static ui_comp_popover_t s_popover;
    static ui_comp_popconfirm_t s_popconfirm;
    static ui_comp_notification_t s_notification;
    static ui_comp_drawer_t s_drawer;
    static ui_comp_menu_t s_menu;
    static ui_comp_dropdown_menu_t s_dropdown_menu;
    static ui_comp_button_t s_show_popover;
    static ui_comp_button_t s_show_popconfirm;
    static ui_comp_button_t s_show_notification;
    static ui_comp_button_t s_show_drawer;
    static ui_comp_button_cfg_t button_cfg;

    (void)ui_comp_popover_init(&s_popover, p_parent,
                               &(ui_comp_popover_cfg_t){.p_text = "Popover"});
    (void)ui_comp_popconfirm_init(&s_popconfirm, p_parent,
                                  &(ui_comp_popconfirm_cfg_t){.p_text = "Confirm?", .cb = ep_cb_popconfirm});
    (void)ui_comp_notification_init(&s_notification, p_parent,
                                    &(ui_comp_notification_cfg_t){.p_title = "Notice", .p_text = "Text"});
    (void)ui_comp_drawer_init(&s_drawer, p_parent,
                              &(ui_comp_drawer_cfg_t){.p_title = "Drawer", .p_text = "Text"});
    (void)ui_comp_menu_init(&s_menu, p_parent,
                            &(ui_comp_menu_cfg_t){.pp_items = s_items, .count = 3U, .cb = ep_cb_menu});
    (void)ui_comp_dropdown_menu_init(&s_dropdown_menu, p_parent,
                                     &(ui_comp_dropdown_menu_cfg_t){.pp_items = s_items, .count = 3U, .cb = ep_cb_menu});

    ep_label(p_parent, "Popover");
    button_cfg = (ui_comp_button_cfg_t){0};
    button_cfg.p_text = "SHOW POPOVER";
    button_cfg.variant = UI_COMP_BUTTON_SECONDARY;
    button_cfg.width = 130;
    button_cfg.height = 36;
    button_cfg.cb = ep_show_popover;
    button_cfg.p_ctx = &s_popover;
    (void)ui_comp_button_init(&s_show_popover, p_parent, &button_cfg);

    ep_label(p_parent, "Popconfirm");
    button_cfg.p_text = "SHOW CONFIRM";
    button_cfg.cb = ep_show_popconfirm;
    button_cfg.p_ctx = &s_popconfirm;
    (void)ui_comp_button_init(&s_show_popconfirm, p_parent, &button_cfg);

    ep_label(p_parent, "Notification");
    button_cfg.p_text = "SHOW NOTICE";
    button_cfg.cb = ep_show_notification;
    button_cfg.p_ctx = &s_notification;
    (void)ui_comp_button_init(&s_show_notification, p_parent, &button_cfg);

    ep_label(p_parent, "Drawer");
    button_cfg.p_text = "SHOW DRAWER";
    button_cfg.cb = ep_show_drawer;
    button_cfg.p_ctx = &s_drawer;
    (void)ui_comp_button_init(&s_show_drawer, p_parent, &button_cfg);
}

static void ep_build_page(lv_obj_t *p_parent, uint32_t page)
{
    switch (page) {
    case 0U:
        ep_build_basic(p_parent);
        break;
    case 1U:
        ep_build_form_a(p_parent);
        break;
    case 2U:
        ep_build_form_b(p_parent);
        break;
    case 3U:
        ep_build_date_a(p_parent);
        break;
    case 4U:
        ep_build_date_b(p_parent);
        break;
    case 5U:
        ep_build_data(p_parent);
        break;
    case 6U:
        ep_build_data_nav(p_parent);
        break;
    default:
        ep_build_overlay(p_parent);
        break;
    }
}

static void ep_refresh_status(void)
{
    if (s_status != NULL) {
        lv_label_set_text_fmt(s_status, "%lu/%u %s E:%lu",
                              (unsigned long)(s_page + 1U), (unsigned)EP_PAGE_COUNT,
                              s_page_names[s_page], (unsigned long)s_events);
    }
}

static void ep_prev_cb(ui_comp_button_t *p_button, void *p_ctx);
static void ep_next_cb(ui_comp_button_t *p_button, void *p_ctx);
void ui_ep_test_show_page(uint32_t page);

void ui_ep_test_init(void)
{
    lv_obj_t *p_top;
    ui_comp_button_cfg_t button_cfg = {0};

    s_page = 0U;
    s_events = 0U;
    g_ep_page = 0U;
    g_ep_events = 0U;

    p_top = lv_obj_create(lv_layer_top());
    if (p_top == NULL) {
        return;
    }
    lv_obj_remove_style_all(p_top);
    lv_obj_add_style(p_top, ui_theme_style(UI_STYLE_CARD),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_top, lv_pct(100), 52);
    lv_obj_align(p_top, LV_ALIGN_TOP_MID, 0, 0);
    lv_obj_set_flex_flow(p_top, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(p_top, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_all(p_top, 6, 0);
    lv_obj_set_style_pad_column(p_top, 6, 0);
    lv_obj_set_scrollable(p_top, false);

    button_cfg.p_text = "PREV";
    button_cfg.variant = UI_COMP_BUTTON_SECONDARY;
    button_cfg.width = 60;
    button_cfg.height = 36;
    button_cfg.cb = ep_prev_cb;
    button_cfg.p_ctx = NULL;
    (void)ui_comp_button_init(&s_prev, p_top, &button_cfg);
    s_status = lv_label_create(p_top);
    if (s_status != NULL) {
        lv_obj_remove_style_all(s_status);
        lv_obj_add_style(s_status, ui_theme_style(UI_STYLE_LABEL_SMALL_MUTED),
                         LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_width(s_status, 150);
        lv_obj_set_style_text_align(s_status, LV_TEXT_ALIGN_CENTER, 0);
        lv_label_set_text(s_status, "1/8 Basic E:0");
    }
    button_cfg.p_text = "NEXT";
    button_cfg.cb = ep_next_cb;
    button_cfg.p_ctx = NULL;
    (void)ui_comp_button_init(&s_next, p_top, &button_cfg);
    ui_ep_test_show_page(0U);
}

void ui_ep_test_show_page(uint32_t page);

void ui_ep_test_show_page(uint32_t page)
{
    lv_obj_t *p_root;
    lv_obj_t *p_screen;

    if (page >= EP_PAGE_COUNT) {
        page = 0U;
    }
    s_page = page;
    g_ep_page = page;
    if (s_content != NULL) {
        lv_obj_del(s_content);
        s_content = NULL;
    }
    p_screen = lv_screen_active();
    lv_obj_add_style(p_screen, ui_theme_style(UI_STYLE_SCREEN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    p_root = lv_obj_create(p_screen);
    if (p_root == NULL) {
        return;
    }
    s_content = p_root;
    lv_obj_remove_style_all(p_root);
    lv_obj_add_style(p_root, ui_theme_style(UI_STYLE_SCREEN),
                     LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(p_root, lv_pct(100), lv_obj_get_height(p_screen) - 52);
    lv_obj_set_pos(p_root, 0, 52);
    lv_obj_set_flex_flow(p_root, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(p_root, 8, 0);
    lv_obj_set_style_pad_row(p_root, 6, 0);
    lv_obj_set_scrollbar_mode(p_root, LV_SCROLLBAR_MODE_AUTO);
    ep_build_page(p_root, page);
    lv_obj_update_layout(p_root);
    {
        lv_mem_monitor_t mon;

        lv_mem_monitor(&mon);
        printf("MEM page %lu free=%lu max=%lu big=%lu\r\n",
               (unsigned long)page, (unsigned long)mon.free_size,
               (unsigned long)mon.max_used,
               (unsigned long)mon.free_biggest_size);
    }
    ep_refresh_status();
    printf("EP page %lu/%u\r\n", (unsigned long)(page + 1U), (unsigned)EP_PAGE_COUNT);
}

static void ep_prev_cb(ui_comp_button_t *p_button, void *p_ctx)
{
    (void)p_button;
    (void)p_ctx;
    ui_ep_test_show_page((s_page == 0U) ? (EP_PAGE_COUNT - 1U) : (s_page - 1U));
}

static void ep_next_cb(ui_comp_button_t *p_button, void *p_ctx)
{
    (void)p_button;
    (void)p_ctx;
    ui_ep_test_show_page((s_page + 1U >= EP_PAGE_COUNT) ? 0U : (s_page + 1U));
}
