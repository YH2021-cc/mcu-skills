/**
 * @file ui_init_template.c
 * @brief UI 入口模板（生成到 ui/generated/ui_init.c）.
 */
#include "ui_init_template.h"
#include "ui_theme.h"
#include "ui_widgets.h"
#include "ui_events.h"
#include "ui_screen_template.h"
#include "ui_custom.h"
#include "lvgl.h"

/* 项目裁剪后的字体对象由 UI 资源/生成器提供. */
extern const lv_font_t font_small;
extern const lv_font_t font_body;
extern const lv_font_t font_title;
extern const lv_font_t font_large;

static const ui_theme_fonts_t s_fonts = {
    .p_small = &font_small,
    .p_body = &font_body,
    .p_title = &font_title,
    .p_large = &font_large,
};

err_t ui_init(void)
{
    err_t e = ui_theme_init(UI_THEME_DARK, &s_fonts);
    if (e != ERR_OK) {
        return e;
    }
    ui_widgets_init();
    /* 实际生成时替换为 manifest 的 initial 屏幕:
     * e = ui_screen_<id>_create(); */
    e = ui_screen_template_create();
    if (e != ERR_OK) {
        return e;
    }
    ui_events_init();
    /* TODO: 如果需要，在这里创建/注册 UI 焦点组和输入设备绑定. */
    ui_custom_init();
    return ERR_OK;
}

void ui_deinit(void)
{
    ui_custom_deinit();
    ui_screen_template_destroy();
}
