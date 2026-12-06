/**
 * @file    app_main.c
 * @brief   裸机应用入口（非阻塞超级循环）
 * @author  [作者]
 * @date    [YYYY-MM-DD]
 * @note    app_main 不直接调 BSP/Components；禁止长时间 HAL_Delay
 */
#include "app_main.h"
#include "app_system.h"
#include "app_config.h"   /* 业务参数（不放引脚） */
#include "app_tem_hum.h"
#include "app_status.h"
#include "app_time.h"

/* ==================== 私有变量 ==================== */
static uint32_t s_last_sample_ms = 0;   /* 上次采样时刻，用于 1s 周期判断 */

/* ==================== 对外接口 ==================== */
void app_main_init(void)
{
    app_system_init();      /* 内部 bsp_board_init() */
    app_time_init();        /* 时基服务 */
    app_status_init();      /* 状态灯服务 */
    app_tem_hum_init();     /* 温湿度服务 */
}

void app_main_poll(void)
{
    uint32_t now_ms = app_time_ms_get();    /* App 时基服务 */

    /* 1s 采样：用时间差，不用阻塞延时 */
    if (now_ms - s_last_sample_ms >= SAMPLE_PERIOD_MS) {
        s_last_sample_ms = now_ms;
        (void)app_tem_hum_update();         /* 采样由 App 服务完成 */
    }

    /* 10ms 级任务：按键扫描、状态机 */
    /* key_event_scan(); */
    /* control_task(); */
}
