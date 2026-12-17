/**
 * @file main.c
 * @brief RTOS 工程入口（模板）.
 *
 * 任务创建、队列、软定时器等由 app_init() 通过 RTOS 适配层完成；
 * 这里的 os_kernel_start() 按所选 RTOS 替换为真实启动函数：
 * - FreeRTOS: vTaskStartScheduler()
 * - Zephyr:   k_thread 创建后由内核调度（无需显式启动，按 zephyr 模板调整）
 * - RT-Thread: rt_system_scheduler_start()
 * 不得把某个 RTOS 的 API 直接写进 app 层；由 middleware/rtos 适配层提供。
 */
#include "board.h"
#include "app.h"
#ifdef APP_USE_GUI
#include "ui_init.h"
#endif

/* 由 middleware/rtos/<rtos> 适配层提供的启动入口；按所选 RTOS 实现. */
extern void os_kernel_start(void);

int main(void)
{
    err_t e = bsp_board_init();
    if (e != ERR_OK) {
        for (;;) {
        }
    }

#ifdef APP_USE_GUI
    /* GUI 项目：bsp_board_init() 必须已经完成 lv_init、显示/输入 port 和 tick 注册. */
    e = ui_init();
    if (e != ERR_OK) {
        for (;;) {
        }
    }
#endif

    e = app_init();
    if (e != ERR_OK) {
#ifdef APP_USE_GUI
        ui_deinit();
#endif
        for (;;) {
        }
    }

    os_kernel_start();
    for (;;) {
    }
}
