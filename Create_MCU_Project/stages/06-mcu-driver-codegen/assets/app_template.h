/**
 * @file app.h
 * @brief 应用层对外接口（模板；实现放 app/app_main.c 等）.
 *
 * 应用层只调用 middleware/drivers/bsp 的公开接口，不包含 HAL/寄存器。
 */
#ifndef APP_H
#define APP_H

#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 初始化应用任务、状态机和服务.
 * @return ERR_OK 成功；其他错误码失败.
 * @note 在 bsp_board_init() 之后调用；GUI 工程在 ui_init() 之后调用；RTOS 工程在创建任务前调用.
 */
err_t app_init(void);

/**
 * @brief 裸机主循环中的周期处理.
 * @note 不得阻塞；不得调用 HAL；任务/事件由 middleware/RTOS 适配层提供.
 */
void app_poll(void);

#ifdef __cplusplus
}
#endif

#endif /* APP_H */
