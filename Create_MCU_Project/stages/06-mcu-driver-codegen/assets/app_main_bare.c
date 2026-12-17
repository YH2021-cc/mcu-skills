/**
 * @file main.c
 * @brief 裸机工程入口（模板）.
 *
 * 启动/系统文件由 Core/ 提供；本文件只做板级初始化、应用初始化、主循环.
 */
#include "board.h"
#include "app.h"
#ifdef APP_USE_GUI
#include "ui_init.h"
#endif

int main(void)
{
    err_t e = bsp_board_init();
    if (e != ERR_OK) {
        /* 板级初始化失败：停在安全点，便于调试器查看错误码；不要继续操作外设. */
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

    for (;;) {
        app_poll();
    }
}
