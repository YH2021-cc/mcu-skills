/**
 * @file ui_screen_template.h
 * @brief 生成屏幕接口模板（生成到 ui/generated/ui_screens/ui_screen_<id>.c/h）.
 *
 * 约束：UI 只接收 app 提供的模型/事件，不直接访问传感器、GPIO、DMA、寄存器.
 * 屏幕创建/销毁按需执行；LVGL 对象只放 .c 内部.
 */
#ifndef UI_SCREEN_TEMPLATE_H
#define UI_SCREEN_TEMPLATE_H

#include <stdint.h>
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint32_t value;
    uint8_t valid;
} ui_screen_template_model_t;

/** @brief 创建本屏控件；由 ui_init 或路由按需调用. */
err_t ui_screen_template_create(void);

/** @brief 销毁本屏控件；由 ui_init 或路由在离开时调用. */
void ui_screen_template_destroy(void);

/** @brief 用 app 提供的模型刷新显示；不得在此读硬件/做业务判断. */
void ui_screen_template_update(const ui_screen_template_model_t *p_model);

#ifdef __cplusplus
}
#endif

#endif /* UI_SCREEN_TEMPLATE_H */
