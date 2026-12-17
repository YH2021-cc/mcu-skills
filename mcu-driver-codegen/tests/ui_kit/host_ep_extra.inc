/*
 * Element Plus-mapped component extra smoke tests.
 * Included by host_v8.c and host_v9.c so the same API contract is tested
 * against both LVGL versions.
 */

static const char *const s_ep_items[] = {"One", "Two", "Three"};
static const ui_comp_tree_item_t s_ep_tree_items[] = {
    {"Root", -1},
    {"Child A", 0},
    {"Child B", 0},
};
static const ui_comp_description_item_t s_ep_desc_items[] = {
    {"Name", "Demo"},
    {"State", "Ready"},
};
static const ui_comp_timeline_item_t s_ep_timeline_items[] = {
    {"09:00", "Start", "boot"},
    {"09:05", "Ready", "done"},
};

#define EP_TEST(comp, ...) do { \
    comp##_t p_comp; \
    if (comp##_init(&p_comp, p_parent, &(comp##_cfg_t)__VA_ARGS__) != ERR_OK) { \
        printf("FAIL extra component: %s\n", #comp); \
        return 1; \
    } \
    comp##_destroy(&p_comp); \
    p_count++; \
} while (0)

static int host_ep_extra_test(lv_obj_t *p_parent)
{
    int p_count = 0;

    EP_TEST(ui_comp_text, { .p_text = "Text" });
    EP_TEST(ui_comp_typography, { .p_text = "Title", .level = UI_COMP_TYPOGRAPHY_H2 });
    EP_TEST(ui_comp_link, { .p_text = "Link" });
    EP_TEST(ui_comp_icon, { .p_symbol = LV_SYMBOL_OK });
    EP_TEST(ui_comp_divider, { .p_text = "Section" });
    EP_TEST(ui_comp_space, { .vertical = false, .gap = 8 });
    EP_TEST(ui_comp_container, { .p_header = "Header", .p_footer = "Footer" });
    EP_TEST(ui_comp_layout, { .cells = 2U, .gap = 8 });
    EP_TEST(ui_comp_scrollbar, { .vertical = true, .min = 0, .max = 100, .value = 20 });
    EP_TEST(ui_comp_splitter, { .vertical = false, .ratio = 500 });
    EP_TEST(ui_comp_form, { .gap = 8 });
    EP_TEST(ui_comp_radio, { .p_text = "Option" });
    EP_TEST(ui_comp_rate, { .value = 3, .max = 5 });
    EP_TEST(ui_comp_avatar, { .p_text = "A", .size = 40, .round = true });
    EP_TEST(ui_comp_tag, { .p_text = "Tag", .severity = UI_COMP_TAG_INFO });
    EP_TEST(ui_comp_result, { .p_title = "Done", .p_description = "Result" });
    EP_TEST(ui_comp_skeleton, { .rows = 3, .height = 12 });
    EP_TEST(ui_comp_descriptions, { .p_items = s_ep_desc_items, .count = 2U, .columns = 2U });
    EP_TEST(ui_comp_timeline, { .p_items = s_ep_timeline_items, .count = 2U, .gap = 6 });
    EP_TEST(ui_comp_calendar, { .year = 2026U, .month = 12U, .day = 17U });
    EP_TEST(ui_comp_steps, { .pp_items = s_ep_items, .count = 3U, .active = 1U });
    EP_TEST(ui_comp_backtop, { .p_text = "TOP" });
    EP_TEST(ui_comp_anchor, { .pp_items = s_ep_items, .count = 3U });
    EP_TEST(ui_comp_breadcrumb, { .pp_items = s_ep_items, .count = 3U });
    EP_TEST(ui_comp_pagination, { .total_pages = 5U, .current = 2U });
    EP_TEST(ui_comp_watermark, { .p_text = "demo" });
    EP_TEST(ui_comp_popover, { .p_text = "Popover" });
    EP_TEST(ui_comp_popconfirm, { .p_text = "Confirm?" });
    EP_TEST(ui_comp_notification, { .p_title = "Notice", .p_text = "Text" });
    EP_TEST(ui_comp_drawer, { .p_title = "Drawer", .p_text = "Text" });
    EP_TEST(ui_comp_color_picker_panel, { .rgb = 0x336699U });
    EP_TEST(ui_comp_color_picker, { .rgb = 0x336699U });
    EP_TEST(ui_comp_date_picker_panel, { .year = 2026U, .month = 12U, .day = 17U });
    EP_TEST(ui_comp_date_picker, { .year = 2026U, .month = 12U, .day = 17U });
    EP_TEST(ui_comp_time_picker, { .hour = 12U, .minute = 30U });
    EP_TEST(ui_comp_time_select, { .p_options = "08:00\n09:00\n10:00" });
    EP_TEST(ui_comp_datetime_picker, { .year = 2026U, .month = 12U, .day = 17U, .hour = 12U, .minute = 30U });
    EP_TEST(ui_comp_tree, { .p_items = s_ep_tree_items, .count = 3U });
    EP_TEST(ui_comp_tree_select, { .p_items = s_ep_tree_items, .count = 3U });
    EP_TEST(ui_comp_input_otp, { .p_value = "123456", .length = 6U });
    EP_TEST(ui_comp_input_tag, { .pp_tags = s_ep_items, .count = 2U });
    EP_TEST(ui_comp_autocomplete, { .p_candidates = "One\nTwo\nThree" });
    EP_TEST(ui_comp_mention, { .p_candidates = "One\nTwo\nThree" });
    EP_TEST(ui_comp_cascader, { .p_options = "A / B\nA / C" });
    EP_TEST(ui_comp_transfer, { .pp_items = s_ep_items, .count = 3U });
    EP_TEST(ui_comp_tabs, { .pp_labels = s_ep_items, .count = 3U });
    EP_TEST(ui_comp_menu, { .pp_items = s_ep_items, .count = 3U });
    EP_TEST(ui_comp_dropdown_menu, { .pp_items = s_ep_items, .count = 3U });
    EP_TEST(ui_comp_collapse, { .p_title = "Collapse", .p_text = "Body", .expanded = true });
    EP_TEST(ui_comp_carousel, { .pp_items = s_ep_items, .count = 3U });
    EP_TEST(ui_comp_infinite_scroll, { .height = 120 });
    EP_TEST(ui_comp_tour, { .pp_steps = s_ep_items, .count = 3U });
    EP_TEST(ui_comp_affix, { .offset = 0 });

    /* Helper/form item is not an Element Plus top-level component, but it is
       part of the mapped Form API and should be smoke-tested as well. */
    {
        ui_comp_form_item_t p_item;
        if (ui_comp_form_item_init(&p_item, p_parent,
                                   &(ui_comp_form_item_cfg_t){ .p_label = "Field" }) != ERR_OK) {
            printf("FAIL extra component: ui_comp_form_item\n");
            return 1;
        }
        ui_comp_form_item_destroy(&p_item);
        p_count++;
    }

    printf("Element Plus extra smoke: PASS (%d components)\n", p_count);
    return 0;
}
