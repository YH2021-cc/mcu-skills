/*
 * Element Plus mapped component event/callback tests.
 * Included by host_v8.c and host_v9.c.
 */

#include "lvgl.h"

#if LVGL_VERSION_MAJOR >= 9
#define EP_SEND(obj, code) ((void)lv_obj_send_event((obj), (code), NULL))
#else
#define EP_SEND(obj, code) ((void)lv_event_send((obj), (code), NULL))
#endif

static int s_ep_ev;

#define EV_CB_VOID(type, name) \
    static void name(type *p, void *p_ctx) { (void)p; (void)p_ctx; s_ep_ev++; }
#define EV_CB_INDEX(type, name) \
    static void name(type *p, uint32_t v, void *p_ctx) { (void)p; (void)v; (void)p_ctx; s_ep_ev++; }
#define EV_CB_I32(type, name) \
    static void name(type *p, int32_t v, void *p_ctx) { (void)p; (void)v; (void)p_ctx; s_ep_ev++; }
#define EV_CB_BOOL(type, name) \
    static void name(type *p, bool v, void *p_ctx) { (void)p; (void)v; (void)p_ctx; s_ep_ev++; }
#define EV_CB_TEXT(type, name) \
    static void name(type *p, const char *p_text, void *p_ctx) { (void)p; (void)p_text; (void)p_ctx; s_ep_ev++; }
#define EV_CB_U32(type, name) \
    static void name(type *p, uint32_t v, void *p_ctx) { (void)p; (void)v; (void)p_ctx; s_ep_ev++; }
#define EV_CB_TRANSFER(type, name) \
    static void name(type *p, uint32_t v, bool moved, void *p_ctx) { (void)p; (void)v; (void)moved; (void)p_ctx; s_ep_ev++; }

EV_CB_VOID(ui_comp_button_t, ev_cb_button)
EV_CB_VOID(ui_comp_link_t, ev_cb_link)
EV_CB_VOID(ui_comp_radio_t, ev_cb_radio)
EV_CB_I32(ui_comp_rate_t, ev_cb_rate)
EV_CB_VOID(ui_comp_input_otp_t, ev_cb_input_otp)
EV_CB_TEXT(ui_comp_input_tag_t, ev_cb_input_tag)
EV_CB_TEXT(ui_comp_autocomplete_t, ev_cb_autocomplete)
EV_CB_TRANSFER(ui_comp_transfer_t, ev_cb_transfer)
EV_CB_INDEX(ui_comp_tree_t, ev_cb_tree)
EV_CB_I32(ui_comp_tree_select_t, ev_cb_tree_select)
EV_CB_INDEX(ui_comp_tabs_t, ev_cb_tabs)
EV_CB_BOOL(ui_comp_collapse_t, ev_cb_collapse)
EV_CB_INDEX(ui_comp_pagination_t, ev_cb_pagination)
EV_CB_BOOL(ui_comp_popconfirm_t, ev_cb_popconfirm)
EV_CB_INDEX(ui_comp_carousel_t, ev_cb_carousel)
EV_CB_INDEX(ui_comp_tour_t, ev_cb_tour)
EV_CB_VOID(ui_comp_backtop_t, ev_cb_backtop)
EV_CB_INDEX(ui_comp_anchor_t, ev_cb_anchor)
EV_CB_INDEX(ui_comp_breadcrumb_t, ev_cb_breadcrumb)
EV_CB_INDEX(ui_comp_steps_t, ev_cb_steps)
EV_CB_INDEX(ui_comp_menu_t, ev_cb_menu)
EV_CB_VOID(ui_comp_dropdown_t, ev_cb_dropdown)

static void ev_cb_color(ui_comp_color_picker_panel_t *p_panel, uint32_t rgb,
                        void *p_ctx)
{
    (void)p_panel;
    (void)rgb;
    (void)p_ctx;
    s_ep_ev++;
}

static void ev_cb_date(ui_comp_date_picker_panel_t *p_panel, uint32_t year,
                       uint32_t month, uint32_t day, void *p_ctx)
{
    (void)p_panel;
    (void)year;
    (void)month;
    (void)day;
    (void)p_ctx;
    s_ep_ev++;
}

static void ev_cb_time(ui_comp_time_picker_t *p_picker, uint32_t hour,
                       uint32_t minute, void *p_ctx)
{
    (void)p_picker;
    (void)hour;
    (void)minute;
    (void)p_ctx;
    s_ep_ev++;
}

static void ev_cb_datetime(ui_comp_datetime_picker_t *p_picker, uint32_t year,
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
    s_ep_ev++;
}

static void ev_cb_calendar(ui_comp_calendar_t *p_calendar,
                           const lv_calendar_date_t *p_date, void *p_ctx)
{
    (void)p_calendar;
    (void)p_date;
    (void)p_ctx;
    s_ep_ev++;
}

#define EV_EXPECT(obj, code, var) do { \
    int p_before = s_ep_ev; \
    EP_SEND((obj), (code)); \
    if (s_ep_ev <= p_before) { \
        printf("FAIL event: %s line %d\n", #var, __LINE__); \
        lv_obj_del((var).p_root); \
        return 1; \
    } \
    lv_obj_del((var).p_root); \
    p_count++; \
} while (0)

static const char *const s_ev_items[] = {"One", "Two", "Three"};
static const ui_comp_tree_item_t s_ev_tree_items[] = {
    {"Root", -1},
    {"Child A", 0},
    {"Child B", 0},
};

static int host_ep_events_test(lv_obj_t *p_parent)
{
    int p_count = 0;

    {
        ui_comp_button_t p_c;
        s_ep_ev = 0;
        if (ui_comp_button_init(&p_c, p_parent,
                                &(ui_comp_button_cfg_t){.p_text = "Button",
                                                        .cb = ev_cb_button}) != ERR_OK) {
            return 1;
        }
        EV_EXPECT(p_c.p_root, LV_EVENT_CLICKED, p_c);
    }
    {
        ui_comp_link_t p_c;
        s_ep_ev = 0;
        if (ui_comp_link_init(&p_c, p_parent,
                              &(ui_comp_link_cfg_t){.p_text = "Link",
                                                    .cb = ev_cb_link}) != ERR_OK) {
            return 1;
        }
        EV_EXPECT(p_c.p_root, LV_EVENT_CLICKED, p_c);
    }
    {
        ui_comp_radio_t p_c;
        s_ep_ev = 0;
        if (ui_comp_radio_init(&p_c, p_parent,
                               &(ui_comp_radio_cfg_t){.p_text = "Radio",
                                                      .cb = ev_cb_radio}) != ERR_OK) {
            return 1;
        }
        EV_EXPECT(p_c.p_root, LV_EVENT_VALUE_CHANGED, p_c);
    }
    {
        ui_comp_rate_t p_c;
        s_ep_ev = 0;
        if (ui_comp_rate_init(&p_c, p_parent,
                              &(ui_comp_rate_cfg_t){.value = 3,
                                                    .max = 5,
                                                    .cb = ev_cb_rate}) != ERR_OK) {
            return 1;
        }
        if (p_c.p_items[2] == NULL) {
            return 1;
        }
        EV_EXPECT(p_c.p_items[2], LV_EVENT_CLICKED, p_c);
    }
    {
        ui_comp_input_otp_t p_c;
        s_ep_ev = 0;
        if (ui_comp_input_otp_init(&p_c, p_parent,
                                   &(ui_comp_input_otp_cfg_t){.p_value = "123456",
                                                               .length = 6U,
                                                               .cb = ev_cb_input_otp}) != ERR_OK) {
            return 1;
        }
        ui_comp_input_otp_set_value(&p_c, "654321");
        EV_EXPECT(p_c.input.p_root, LV_EVENT_VALUE_CHANGED, p_c);
    }
    {
        ui_comp_input_tag_t p_c;
        s_ep_ev = 0;
        if (ui_comp_input_tag_init(&p_c, p_parent,
                                   &(ui_comp_input_tag_cfg_t){.pp_tags = s_ev_items,
                                                               .count = 1U,
                                                               .cb = ev_cb_input_tag}) != ERR_OK) {
            return 1;
        }
        ui_comp_textarea_set_text(&p_c.input, "NewTag");
        EV_EXPECT(p_c.add.p_root, LV_EVENT_CLICKED, p_c);
    }
    {
        ui_comp_autocomplete_t p_c;
        s_ep_ev = 0;
        if (ui_comp_autocomplete_init(&p_c, p_parent,
                                      &(ui_comp_autocomplete_cfg_t){
                                          .p_candidates = "One\nTwo\nThree",
                                          .cb = ev_cb_autocomplete}) != ERR_OK) {
            return 1;
        }
        ui_comp_dropdown_set_selected(&p_c.suggestions, 1U);
        EV_EXPECT(p_c.suggestions.p_root, LV_EVENT_VALUE_CHANGED, p_c);
    }
    {
        ui_comp_transfer_t p_c;
        s_ep_ev = 0;
        if (ui_comp_transfer_init(&p_c, p_parent,
                                  &(ui_comp_transfer_cfg_t){.pp_items = s_ev_items,
                                                              .count = 3U,
                                                              .cb = ev_cb_transfer}) != ERR_OK) {
            return 1;
        }
        ui_comp_checkbox_set_checked(&p_c.left[0], true);
        EV_EXPECT(p_c.add.p_root, LV_EVENT_CLICKED, p_c);
    }
    {
        ui_comp_tree_t p_c;
        s_ep_ev = 0;
        if (ui_comp_tree_init(&p_c, p_parent,
                              &(ui_comp_tree_cfg_t){.p_items = s_ev_tree_items,
                                                    .count = 3U,
                                                    .cb = ev_cb_tree}) != ERR_OK) {
            return 1;
        }
        EV_EXPECT(p_c.p_labels[1], LV_EVENT_CLICKED, p_c);
    }
    {
        ui_comp_tree_select_t p_c;
        s_ep_ev = 0;
        if (ui_comp_tree_select_init(&p_c, p_parent,
                                     &(ui_comp_tree_select_cfg_t){
                                         .p_items = s_ev_tree_items,
                                         .count = 3U,
                                         .cb = ev_cb_tree_select}) != ERR_OK) {
            return 1;
        }
        EV_EXPECT(p_c.tree.p_labels[1], LV_EVENT_CLICKED, p_c);
    }
    {
        ui_comp_tabs_t p_c;
        s_ep_ev = 0;
        if (ui_comp_tabs_init(&p_c, p_parent,
                              &(ui_comp_tabs_cfg_t){.pp_labels = s_ev_items,
                                                    .count = 3U,
                                                    .cb = ev_cb_tabs}) != ERR_OK) {
            return 1;
        }
        EV_EXPECT(p_c.header.items[1].p_button, LV_EVENT_CLICKED, p_c);
    }
    {
        ui_comp_collapse_t p_c;
        s_ep_ev = 0;
        if (ui_comp_collapse_init(&p_c, p_parent,
                                  &(ui_comp_collapse_cfg_t){.p_title = "Collapse",
                                                            .p_text = "Body",
                                                            .cb = ev_cb_collapse}) != ERR_OK) {
            return 1;
        }
        EV_EXPECT(p_c.header.p_root, LV_EVENT_CLICKED, p_c);
    }
    {
        ui_comp_pagination_t p_c;
        s_ep_ev = 0;
        if (ui_comp_pagination_init(&p_c, p_parent,
                                    &(ui_comp_pagination_cfg_t){.total_pages = 5U,
                                                                .current = 2U,
                                                                .cb = ev_cb_pagination}) != ERR_OK) {
            return 1;
        }
        EV_EXPECT(p_c.next.p_root, LV_EVENT_CLICKED, p_c);
    }
    {
        ui_comp_popconfirm_t p_c;
        s_ep_ev = 0;
        if (ui_comp_popconfirm_init(&p_c, p_parent,
                                    &(ui_comp_popconfirm_cfg_t){.p_text = "Confirm?",
                                                                .cb = ev_cb_popconfirm}) != ERR_OK) {
            return 1;
        }
        EV_EXPECT(p_c.confirm.p_root, LV_EVENT_CLICKED, p_c);
    }
    {
        ui_comp_carousel_t p_c;
        s_ep_ev = 0;
        if (ui_comp_carousel_init(&p_c, p_parent,
                                  &(ui_comp_carousel_cfg_t){.pp_items = s_ev_items,
                                                              .count = 3U,
                                                              .cb = ev_cb_carousel}) != ERR_OK) {
            return 1;
        }
        EV_EXPECT(p_c.next.p_root, LV_EVENT_CLICKED, p_c);
    }
    {
        ui_comp_tour_t p_c;
        s_ep_ev = 0;
        if (ui_comp_tour_init(&p_c, p_parent,
                              &(ui_comp_tour_cfg_t){.pp_steps = s_ev_items,
                                                    .count = 3U,
                                                    .cb = ev_cb_tour}) != ERR_OK) {
            return 1;
        }
        EV_EXPECT(p_c.next.p_root, LV_EVENT_CLICKED, p_c);
    }
    {
        ui_comp_backtop_t p_c;
        s_ep_ev = 0;
        if (ui_comp_backtop_init(&p_c, p_parent,
                                 &(ui_comp_backtop_cfg_t){.p_text = "TOP",
                                                          .cb = ev_cb_backtop}) != ERR_OK) {
            return 1;
        }
        EV_EXPECT(p_c.button.p_root, LV_EVENT_CLICKED, p_c);
    }
    {
        ui_comp_anchor_t p_c;
        s_ep_ev = 0;
        if (ui_comp_anchor_init(&p_c, p_parent,
                                &(ui_comp_anchor_cfg_t){.pp_items = s_ev_items,
                                                        .count = 3U,
                                                        .cb = ev_cb_anchor}) != ERR_OK) {
            return 1;
        }
        EV_EXPECT(p_c.p_items[1], LV_EVENT_CLICKED, p_c);
    }
    {
        ui_comp_breadcrumb_t p_c;
        s_ep_ev = 0;
        if (ui_comp_breadcrumb_init(&p_c, p_parent,
                                    &(ui_comp_breadcrumb_cfg_t){.pp_items = s_ev_items,
                                                                .count = 3U,
                                                                .cb = ev_cb_breadcrumb}) != ERR_OK) {
            return 1;
        }
        EV_EXPECT(p_c.p_items[1], LV_EVENT_CLICKED, p_c);
    }
    {
        ui_comp_steps_t p_c;
        s_ep_ev = 0;
        if (ui_comp_steps_init(&p_c, p_parent,
                               &(ui_comp_steps_cfg_t){.pp_items = s_ev_items,
                                                      .count = 3U,
                                                      .active = 1U,
                                                      .cb = ev_cb_steps}) != ERR_OK) {
            return 1;
        }
        EV_EXPECT(p_c.p_items[1], LV_EVENT_CLICKED, p_c);
    }
    {
        ui_comp_menu_t p_c;
        s_ep_ev = 0;
        if (ui_comp_menu_init(&p_c, p_parent,
                              &(ui_comp_menu_cfg_t){.pp_items = s_ev_items,
                                                    .count = 3U,
                                                    .cb = ev_cb_menu}) != ERR_OK) {
            return 1;
        }
        if (p_c.list.item_count < 2U || p_c.list.items[1].p_button == NULL) {
            return 1;
        }
        EV_EXPECT(p_c.list.items[1].p_button, LV_EVENT_CLICKED, p_c);
    }
    {
        ui_comp_time_picker_t p_c;
        s_ep_ev = 0;
        if (ui_comp_time_picker_init(&p_c, p_parent,
                                     &(ui_comp_time_picker_cfg_t){.hour = 12U,
                                                                  .minute = 30U,
                                                                  .cb = ev_cb_time}) != ERR_OK) {
            return 1;
        }
        ui_comp_roller_set_selected(&p_c.hour, 2U);
        EV_EXPECT(p_c.hour.p_root, LV_EVENT_VALUE_CHANGED, p_c);
    }
    {
        ui_comp_color_picker_panel_t p_c;
        s_ep_ev = 0;
        if (ui_comp_color_picker_panel_init(&p_c, p_parent,
                                            &(ui_comp_color_picker_panel_cfg_t){
                                                .rgb = 0x336699U,
                                                .cb = ev_cb_color}) != ERR_OK) {
            return 1;
        }
        ui_comp_slider_set_value(&p_c.r, 200);
        EV_EXPECT(p_c.r.p_root, LV_EVENT_VALUE_CHANGED, p_c);
    }
    {
        ui_comp_datetime_picker_t p_c;
        s_ep_ev = 0;
        if (ui_comp_datetime_picker_init(&p_c, p_parent,
                                         &(ui_comp_datetime_picker_cfg_t){
                                             .year = 2026U,
                                             .month = 12U,
                                             .day = 17U,
                                             .hour = 12U,
                                             .minute = 30U,
                                             .cb = ev_cb_datetime}) != ERR_OK) {
            return 1;
        }
        ui_comp_roller_set_selected(&p_c.time.hour, 4U);
        EV_EXPECT(p_c.time.hour.p_root, LV_EVENT_VALUE_CHANGED, p_c);
    }
    {
        ui_comp_time_select_t p_c;
        s_ep_ev = 0;
        if (ui_comp_time_select_init(&p_c, p_parent,
                                     &(ui_comp_time_select_cfg_t){
                                         .p_options = "08:00\n09:00\n10:00",
                                         .cb = ev_cb_dropdown}) != ERR_OK) {
            return 1;
        }
        ui_comp_dropdown_set_selected(&p_c, 1U);
        EV_EXPECT(p_c.p_root, LV_EVENT_VALUE_CHANGED, p_c);
    }

    printf("Element Plus event tests: PASS (%d events)\n", p_count);
    return 0;
}
