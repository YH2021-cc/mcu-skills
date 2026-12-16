/**
 * @file ui_screen_template.c
 * @brief UI 屏幕接口模板实现（占位；接入 LVGL 时替换屏幕创建/刷新代码）.
 */
#include <stddef.h>
#include "ui_screen_template.h"

void ui_screen_init(void)
{
    /* TODO: 在此创建 LVGL 对象、绑定回调；回调只向 app 投递事件. */
}

void ui_screen_update(const ui_screen_model_t *p_model)
{
    if (p_model == NULL) {
        return;
    }
    /* TODO: 根据 p_model 更新标签/进度条等控件；不要读硬件. */
}
