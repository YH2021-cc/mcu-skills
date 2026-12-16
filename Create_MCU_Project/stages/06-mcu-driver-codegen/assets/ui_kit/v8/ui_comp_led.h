/**
 * @file    ui_comp_led.h
 * @brief   LVGL v8 状态灯组件（lv_obj 圆形样式）
 * @details 不用 lv_led 是因为 lv_led 的颜色是对象字段，不随 lv_style 运行期更新；
 *          这里用 lv_obj + theme style 保证深/浅主题切换自动生效。
 */
#ifndef UI_COMP_LED_H
#define UI_COMP_LED_H

#include <stdbool.h>
#include <stdint.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    lv_obj_t *p_root;
} ui_comp_led_t;

typedef struct {
    bool on;
    int32_t size;           /* 0 -> 12 */
} ui_comp_led_cfg_t;

err_t ui_comp_led_init(ui_comp_led_t *p_led, lv_obj_t *p_parent,
                       const ui_comp_led_cfg_t *p_cfg);
void ui_comp_led_destroy(ui_comp_led_t *p_led);
void ui_comp_led_set_on(ui_comp_led_t *p_led, bool on);
bool ui_comp_led_get_on(const ui_comp_led_t *p_led);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_LED_H */
