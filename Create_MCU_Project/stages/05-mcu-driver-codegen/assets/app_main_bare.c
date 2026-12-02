/**
 * @file    app_main.c
 * @brief   裸机应用入口（非阻塞超级循环）
 * @author  [作者]
 * @date    [YYYY-MM-DD]
 * @note    禁止在 app_main_poll 里使用长时间 HAL_Delay
 */
#include "app_main.h"
#include "app_config.h"   /* 业务参数（不放引脚） */
#include "bsp_delay.h"
#include "bsp_usart.h"
/* #include "bsp_dht11.h" ... */

/* ==================== 私有变量 ==================== */
static uint32_t s_last_sample_ms = 0;   /* 上次采样时刻，用于 1s 周期判断 */

/* ==================== 对外接口 ==================== */
void app_main_init(void)
{
    bsp_delay_init();
    bsp_usart_init();
    /* module_init(); */
}

void app_main_poll(void)
{
    uint32_t now_ms = HAL_GetTick();    /* 当前毫秒时刻 */

    /* 1s 采样：用时间差，不用阻塞延时 */
    if (now_ms - s_last_sample_ms >= SAMPLE_PERIOD_MS) {
        s_last_sample_ms = now_ms;
        /* if (dht11_temp_humi_read(&g_dht11_data) == BSP_OK) { ... } */
    }

    /* 10ms 级任务：按键扫描、状态机 */
    /* key_event_scan(); */
    /* control_task(); */
}
