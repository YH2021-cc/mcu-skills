/**
 * @file    ui_home.c
 * @brief   主页界面（LVGL）
 * @note    只在 UI 任务中调用；其他任务通过队列/消息通知
 */
#include "ui_home.h"
#include "lvgl.h"

/* ==================== 私有变量 ==================== */
static lv_obj_t *s_p_label_temp;   /* 温度标签对象指针 */
static lv_obj_t *s_p_label_humi;   /* 湿度标签对象指针 */

/* ==================== 对外接口 ==================== */
void ui_home_create(void)
{
    lv_obj_t *p_scr = lv_obj_create(NULL);   /* 主页屏幕对象指针 */

    lv_obj_set_style_bg_color(p_scr, lv_color_black(), 0);

    s_p_label_temp = lv_label_create(p_scr);
    lv_label_set_text(s_p_label_temp, "Temp: --.-C");
    lv_obj_set_style_text_color(s_p_label_temp, lv_color_white(), 0);
    lv_obj_align(s_p_label_temp, LV_ALIGN_TOP_LEFT, 8, 8);

    s_p_label_humi = lv_label_create(p_scr);
    lv_label_set_text(s_p_label_humi, "Humi: --.-%");
    lv_obj_set_style_text_color(s_p_label_humi, lv_color_white(), 0);
    lv_obj_align(s_p_label_humi, LV_ALIGN_TOP_LEFT, 8, 32);

    lv_scr_load(p_scr);
}

void ui_home_update(float temp_c, float humi_pct)
{
    char buf[24];   /* 格式化缓存 */

    lv_snprintf(buf, sizeof(buf), "Temp: %.1fC", temp_c);
    lv_label_set_text(s_p_label_temp, buf);

    lv_snprintf(buf, sizeof(buf), "Humi: %.1f%%", humi_pct);
    lv_label_set_text(s_p_label_humi, buf);
}
