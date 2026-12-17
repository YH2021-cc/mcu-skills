#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include "lvgl.h"
#include "ui_kit.h"
#include "host_ep_extra.inc"
#include "host_ep_events.inc"

#define HOR_RES 320
#define VER_RES 240

static lv_color_t s_pixels[HOR_RES * VER_RES];
static lv_disp_draw_buf_t s_draw_buf;
static lv_disp_drv_t s_disp_drv;

static ui_comp_button_t s_button;
static ui_comp_card_t s_card;
static ui_comp_status_bar_t s_status_bar;
static ui_comp_metric_t s_metric;
static ui_comp_dialog_t s_dialog;
static ui_comp_switch_t s_switch;
static ui_comp_slider_t s_slider;
static ui_comp_progress_t s_progress;
static ui_comp_checkbox_t s_checkbox;
static ui_comp_arc_t s_arc;
static ui_comp_spinner_t s_spinner;
static ui_comp_textarea_t s_textarea;
static ui_comp_dropdown_t s_dropdown;
static ui_comp_list_t s_list;
static ui_comp_led_t s_led;
static ui_comp_roller_t s_roller;
static ui_comp_spinbox_t s_spinbox;
static ui_comp_table_t s_table;
static ui_comp_chart_t s_chart;
static ui_comp_keyboard_t s_keyboard;
static ui_comp_navbar_t s_navbar;
static ui_comp_toast_t s_toast;
static ui_comp_loading_t s_loading;
static ui_comp_empty_t s_empty;
static ui_comp_error_t s_error;
static ui_comp_badge_t s_badge;
static ui_comp_banner_t s_banner;
static ui_comp_tooltip_t s_tooltip;
static ui_comp_segmented_t s_segmented;
static ui_comp_stepper_t s_stepper;

static void flush_cb(lv_disp_drv_t *p_drv, const lv_area_t *p_area, lv_color_t *p_color)
{
    (void)p_area;
    (void)p_color;
    lv_disp_flush_ready(p_drv);
}

#define CHECK(call) do { \
    if ((call) != ERR_OK) { \
        printf("FAIL line %d: %s\n", __LINE__, #call); \
        return 1; \
    } \
} while (0)

int main(void)
{
    lv_obj_t *p_root;
    ui_theme_fonts_t fonts;
    ui_comp_button_cfg_t button_cfg = {0};
    ui_comp_card_cfg_t card_cfg = {0};
    ui_comp_status_bar_cfg_t status_cfg = {0};
    ui_comp_metric_cfg_t metric_cfg = {0};
    ui_comp_dialog_cfg_t dialog_cfg = {0};
    ui_comp_switch_cfg_t switch_cfg = {0};
    ui_comp_slider_cfg_t slider_cfg = {0};
    ui_comp_progress_cfg_t progress_cfg = {0};
    ui_comp_checkbox_cfg_t checkbox_cfg = {0};
    ui_comp_arc_cfg_t arc_cfg = {0};
    ui_comp_spinner_cfg_t spinner_cfg = {0};
    ui_comp_textarea_cfg_t textarea_cfg = {0};
    ui_comp_dropdown_cfg_t dropdown_cfg = {0};
    ui_comp_led_cfg_t led_cfg = {0};
    ui_comp_roller_cfg_t roller_cfg = {0};
    ui_comp_spinbox_cfg_t spinbox_cfg = {0};
    ui_comp_table_cfg_t table_cfg = {0};
    ui_comp_chart_cfg_t chart_cfg = {0};
    ui_comp_keyboard_cfg_t keyboard_cfg = {0};
    ui_comp_navbar_cfg_t navbar_cfg = {0};
    ui_comp_toast_cfg_t toast_cfg = {0};
    ui_comp_loading_cfg_t loading_cfg = {0};
    ui_comp_empty_cfg_t empty_cfg = {0};
    ui_comp_error_cfg_t error_cfg = {0};
    ui_comp_badge_cfg_t badge_cfg = {0};
    ui_comp_banner_cfg_t banner_cfg = {0};
    ui_comp_tooltip_cfg_t tooltip_cfg = {0};
    ui_comp_segmented_cfg_t segmented_cfg = {0};
    ui_comp_stepper_cfg_t stepper_cfg = {0};
    static const char *const segment_labels[] = {"A", "B", "C"};
    static const int32_t chart_values[] = {1, 3, 2, 4, 3};

    lv_init();
    lv_disp_draw_buf_init(&s_draw_buf, s_pixels, NULL, HOR_RES * VER_RES);
    lv_disp_drv_init(&s_disp_drv);
    s_disp_drv.hor_res = HOR_RES;
    s_disp_drv.ver_res = VER_RES;
    s_disp_drv.flush_cb = flush_cb;
    s_disp_drv.draw_buf = &s_draw_buf;
    s_disp_drv.full_refresh = 1;
    (void)lv_disp_drv_register(&s_disp_drv);

    fonts.p_small = &lv_font_montserrat_12;
    fonts.p_body = &lv_font_montserrat_16;
    fonts.p_title = &lv_font_montserrat_24;
    fonts.p_large = &lv_font_montserrat_40;
    CHECK(ui_theme_init(UI_THEME_DARK, &fonts));

    p_root = lv_obj_create(lv_scr_act());
    if (p_root == NULL) {
        return 2;
    }
    lv_obj_set_size(p_root, lv_pct(100), lv_pct(100));

    button_cfg.p_text = "Start";
    button_cfg.variant = UI_COMP_BUTTON_PRIMARY;
    CHECK(ui_comp_button_init(&s_button, p_root, &button_cfg));
    card_cfg.p_title = "Card";
    CHECK(ui_comp_card_init(&s_card, p_root, &card_cfg));
    status_cfg.p_left = "Room";
    status_cfg.p_right = "12:00";
    CHECK(ui_comp_status_bar_init(&s_status_bar, p_root, &status_cfg));
    metric_cfg.p_title = "TEMP";
    metric_cfg.p_value = "24.8";
    metric_cfg.p_unit = "C";
    metric_cfg.p_state = "OK";
    CHECK(ui_comp_metric_init(&s_metric, p_root, &metric_cfg));
    dialog_cfg.p_title = "Confirm";
    dialog_cfg.p_message = "Proceed?";
    dialog_cfg.width = 200;
    CHECK(ui_comp_dialog_init(&s_dialog, p_root, &dialog_cfg));
    switch_cfg.checked = true;
    CHECK(ui_comp_switch_init(&s_switch, p_root, &switch_cfg));
    slider_cfg.min = 0;
    slider_cfg.max = 100;
    slider_cfg.value = 50;
    CHECK(ui_comp_slider_init(&s_slider, p_root, &slider_cfg));
    progress_cfg.min = 0;
    progress_cfg.max = 100;
    progress_cfg.value = 50;
    CHECK(ui_comp_progress_init(&s_progress, p_root, &progress_cfg));
    checkbox_cfg.p_text = "Check";
    checkbox_cfg.checked = true;
    CHECK(ui_comp_checkbox_init(&s_checkbox, p_root, &checkbox_cfg));
    arc_cfg.min = 0;
    arc_cfg.max = 100;
    arc_cfg.value = 50;
    arc_cfg.p_value_text = "50";
    CHECK(ui_comp_arc_init(&s_arc, p_root, &arc_cfg));
    spinner_cfg.size = 24;
    CHECK(ui_comp_spinner_init(&s_spinner, p_root, &spinner_cfg));
    textarea_cfg.p_text = "abc";
    textarea_cfg.p_placeholder = "Name";
    textarea_cfg.one_line = true;
    CHECK(ui_comp_textarea_init(&s_textarea, p_root, &textarea_cfg));
    dropdown_cfg.p_options = "A\nB\nC";
    dropdown_cfg.selected = 1;
    CHECK(ui_comp_dropdown_init(&s_dropdown, p_root, &dropdown_cfg));
    CHECK(ui_comp_list_init(&s_list, p_root, 120, 80, NULL, NULL));
    CHECK(ui_comp_list_add_text(&s_list, "Header"));
    CHECK(ui_comp_list_add_item(&s_list, "Item"));
    led_cfg.on = true;
    CHECK(ui_comp_led_init(&s_led, p_root, &led_cfg));
    roller_cfg.p_options = "1\n2\n3";
    roller_cfg.selected = 1;
    CHECK(ui_comp_roller_init(&s_roller, p_root, &roller_cfg));
    spinbox_cfg.min = 0;
    spinbox_cfg.max = 99;
    spinbox_cfg.value = 12;
    CHECK(ui_comp_spinbox_init(&s_spinbox, p_root, &spinbox_cfg));
    table_cfg.rows = 2;
    table_cfg.cols = 2;
    CHECK(ui_comp_table_init(&s_table, p_root, &table_cfg));
    chart_cfg.min = 0;
    chart_cfg.max = 10;
    chart_cfg.point_count = 5;
    chart_cfg.p_values = chart_values;
    chart_cfg.value_count = 5;
    CHECK(ui_comp_chart_init(&s_chart, p_root, &chart_cfg));
    keyboard_cfg.p_textarea = &s_textarea;
    keyboard_cfg.mode = LV_KEYBOARD_MODE_TEXT_LOWER;
    CHECK(ui_comp_keyboard_init(&s_keyboard, p_root, &keyboard_cfg));
    navbar_cfg.p_title = "Settings";
    navbar_cfg.p_back_text = "<";
    navbar_cfg.p_action_text = "Save";
    CHECK(ui_comp_navbar_init(&s_navbar, p_root, &navbar_cfg));
    toast_cfg.p_text = "Saved";
    toast_cfg.visible = true;
    CHECK(ui_comp_toast_init(&s_toast, p_root, &toast_cfg));
    loading_cfg.p_text = "Loading";
    CHECK(ui_comp_loading_init(&s_loading, p_root, &loading_cfg));
    empty_cfg.p_title = "None";
    empty_cfg.p_message = "No data";
    empty_cfg.p_action_text = "Add";
    CHECK(ui_comp_empty_init(&s_empty, p_root, &empty_cfg));
    error_cfg.p_title = "Error";
    error_cfg.p_message = "Failed";
    error_cfg.p_action_text = "Retry";
    CHECK(ui_comp_error_init(&s_error, p_root, &error_cfg));
    badge_cfg.p_text = "INFO";
    badge_cfg.severity = UI_COMP_BADGE_INFO;
    CHECK(ui_comp_badge_init(&s_badge, p_root, &badge_cfg));
    banner_cfg.p_text = "Notice";
    banner_cfg.p_action_text = "Open";
    banner_cfg.severity = UI_COMP_BANNER_WARNING;
    CHECK(ui_comp_banner_init(&s_banner, p_root, &banner_cfg));
    tooltip_cfg.p_text = "Help";
    tooltip_cfg.visible = true;
    CHECK(ui_comp_tooltip_init(&s_tooltip, p_root, &tooltip_cfg));
    segmented_cfg.pp_labels = segment_labels;
    segmented_cfg.count = 3U;
    segmented_cfg.selected = 0U;
    CHECK(ui_comp_segmented_init(&s_segmented, p_root, &segmented_cfg));
    stepper_cfg.min = 0;
    stepper_cfg.max = 10;
    stepper_cfg.value = 5;
    CHECK(ui_comp_stepper_init(&s_stepper, p_root, &stepper_cfg));

    ui_comp_button_set_text(&s_button, "Run");
    ui_comp_button_set_enabled(&s_button, false);
    ui_comp_metric_set_value(&s_metric, "25.0");
    ui_comp_switch_set_checked(&s_switch, false);
    ui_comp_slider_set_value(&s_slider, 60);
    ui_comp_progress_set_value(&s_progress, 60);
    ui_comp_checkbox_set_checked(&s_checkbox, false);
    ui_comp_arc_set_value(&s_arc, 60);
    ui_comp_arc_set_text(&s_arc, "60");
    ui_comp_textarea_set_text(&s_textarea, "hello");
    ui_comp_dropdown_set_selected(&s_dropdown, 2U);
    ui_comp_led_set_on(&s_led, false);
    ui_comp_roller_set_selected(&s_roller, 2U);
    ui_comp_spinbox_set_value(&s_spinbox, 42);
    ui_comp_table_set_cell(&s_table, 0U, 0U, "A");
    ui_comp_table_set_col_width(&s_table, 0U, 80);
    ui_comp_chart_set_next(&s_chart, 7);
    ui_comp_keyboard_set_textarea(&s_keyboard, &s_textarea);
    ui_comp_keyboard_set_mode(&s_keyboard, LV_KEYBOARD_MODE_NUMBER);
    ui_comp_navbar_set_title(&s_navbar, "Home");
    ui_comp_toast_set_text(&s_toast, "Done");
    ui_comp_loading_set_text(&s_loading, "Loading...");
    ui_comp_badge_set_text(&s_badge, "WARN");
    ui_comp_badge_set_severity(&s_badge, UI_COMP_BADGE_WARNING);
    ui_comp_banner_set_text(&s_banner, "Changed");
    ui_comp_tooltip_set_text(&s_tooltip, "Tip");
    ui_comp_tooltip_hide(&s_tooltip);
    ui_comp_tooltip_show(&s_tooltip);
    ui_comp_segmented_set_selected(&s_segmented, 2U);
    ui_comp_stepper_set_value(&s_stepper, 6);

    if (ui_comp_switch_get_checked(&s_switch) ||
        ui_comp_slider_get_value(&s_slider) != 60 ||
        ui_comp_progress_get_value(&s_progress) != 60 ||
        ui_comp_checkbox_get_checked(&s_checkbox) ||
        ui_comp_led_get_on(&s_led) ||
        ui_comp_spinbox_get_value(&s_spinbox) != 42 ||
        ui_comp_dropdown_get_selected(&s_dropdown) != 2U ||
        ui_comp_segmented_get_selected(&s_segmented) != 2U ||
        ui_comp_stepper_get_value(&s_stepper) != 6) {
        printf("FAIL state checks\n");
        return 3;
    }
    if (host_ep_extra_test(p_root) != 0) {
        return 4;
    }
    if (host_ep_events_test(p_root) != 0) {
        return 5;
    }
    CHECK(ui_theme_set_mode(UI_THEME_LIGHT));
    CHECK(ui_theme_set_mode(UI_THEME_DARK));

    printf("v8 ui_kit smoke: PASS (%d components)\n", 83);
    return 0;
}
