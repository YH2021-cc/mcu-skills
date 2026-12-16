/**
 * @file ui_screen_template.h
 * @brief UI 屏幕接口模板（LVGL/其他 GUI 的屏幕实现由项目填充）.
 *
 * 约束：UI 只接收 app 提供的模型/事件，不直接访问传感器、GPIO、DMA、寄存器.
 */
#ifndef UI_SCREEN_TEMPLATE_H
#define UI_SCREEN_TEMPLATE_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint32_t value;
    uint8_t valid;
} ui_screen_model_t;

/** @brief 创建/加载屏幕控件；只调用一次，具体 LVGL 对象放 .c 内部. */
void ui_screen_init(void);

/** @brief 用 app 提供的模型刷新显示；不得在此读硬件/做业务判断. */
void ui_screen_update(const ui_screen_model_t *p_model);

#ifdef __cplusplus
}
#endif

#endif /* UI_SCREEN_TEMPLATE_H */
