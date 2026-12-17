/**
 * @file    ui_comp_time_picker.h
 * @brief   LVGL v8 时间选择器
 */
#ifndef UI_COMP_TIME_PICKER_H
#define UI_COMP_TIME_PICKER_H

#include <stdint.h>
#include "lvgl.h"
#include "err.h"
#include "ui_comp_roller.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_time_picker_s ui_comp_time_picker_t;
typedef void (*ui_comp_time_picker_cb_t)(ui_comp_time_picker_t *p_picker,
                                          uint32_t hour, uint32_t minute,
                                          void *p_ctx);

typedef struct {
    uint32_t hour;
    uint32_t minute;
    ui_comp_time_picker_cb_t cb;
    void *p_ctx;
} ui_comp_time_picker_cfg_t;

struct ui_comp_time_picker_s {
    lv_obj_t *p_root;
    ui_comp_roller_t hour;
    ui_comp_roller_t minute;
    uint32_t value_hour;
    uint32_t value_minute;
    ui_comp_time_picker_cb_t cb;
    void *p_ctx;
};

err_t ui_comp_time_picker_init(ui_comp_time_picker_t *p_picker, lv_obj_t *p_parent,
                               const ui_comp_time_picker_cfg_t *p_cfg);
void ui_comp_time_picker_destroy(ui_comp_time_picker_t *p_picker);
void ui_comp_time_picker_set_time(ui_comp_time_picker_t *p_picker, uint32_t hour,
                                  uint32_t minute);
void ui_comp_time_picker_get_time(const ui_comp_time_picker_t *p_picker,
                                  uint32_t *p_hour, uint32_t *p_minute);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_TIME_PICKER_H */
