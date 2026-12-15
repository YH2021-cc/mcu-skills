/**
 * @file main.c
 * @brief 裸机工程入口（模板）.
 *
 * 启动/系统文件由 Core/ 提供；本文件只做板级初始化、应用初始化、主循环.
 */
#include "board.h"
#include "app.h"

int main(void)
{
    err_t e = bsp_board_init();
    if (e != ERR_OK) {
        /* 板级初始化失败：停在安全点，便于调试器查看错误码；不要继续操作外设. */
        for (;;) {
        }
    }

    e = app_init();
    if (e != ERR_OK) {
        for (;;) {
        }
    }

    for (;;) {
        app_poll();
    }
}
