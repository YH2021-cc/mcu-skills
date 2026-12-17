/**
 * @file ui_screen_template.c
 * @brief 生成屏幕接口模板（生成到 ui/generated/ui_screens/ui_screen_<id>.c）.
 */
#include <stddef.h>
#include "ui_screen_template.h"

err_t ui_screen_template_create(void)
{
    /* TODO: 在此创建本屏 LVGL 对象、绑定生成事件，返回 err_t. */
    return ERR_OK;
}

void ui_screen_template_destroy(void)
{
    /* TODO: 删除本屏 LVGL 对象；保持可重复调用. */
}

void ui_screen_template_update(const ui_screen_template_model_t *p_model)
{
    if (p_model == NULL) {
        return;
    }
    /* TODO: 根据 p_model 更新标签/进度条等控件；不要读硬件/写业务. */
}
