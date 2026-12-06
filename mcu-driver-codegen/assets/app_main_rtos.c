/**
 * @file    app_main.c
 * @brief   FreeRTOS 应用入口：初始化、创建队列/互斥/任务
 * @author  [作者]
 * @date    [YYYY-MM-DD]
 * @note    app_main 不直接调 BSP/Components；任务优先级：控制 > 传感 > 通信 > UI
 */
#include "app_main.h"
#include "app_system.h"
#include "app_config.h"   /* 业务参数（不放引脚） */
#include "app_common.h"   /* struct app_sensor_data */
#include "app_tem_hum.h"
#include "app_time.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"

/* ==================== 全局句柄 ==================== */
QueueHandle_t     g_sensor_queue;   /* 传感器数据队列（传 struct app_sensor_data） */
SemaphoreHandle_t g_i2c_mutex;      /* I2C 总线互斥，保护多器件访问 */

/* ==================== 任务声明 ==================== */
static void vTaskControl(void *p_arg);
static void vTaskSensor(void *p_arg);
static void vTaskComm(void *p_arg);
static void vTaskUI(void *p_arg);

/* ==================== 入口 ==================== */
void app_main(void)
{
    app_system_init();      /* 内部 bsp_board_init() */

    /* 生产环境优先用 xQueueCreateStatic / xTaskCreateStatic，避免堆碎片 */
    g_sensor_queue = xQueueCreate(8U, sizeof(struct app_sensor_data));
    g_i2c_mutex    = xSemaphoreCreateMutex();

    xTaskCreate(vTaskControl, "ctrl",  256U, NULL, 4U, NULL);
    xTaskCreate(vTaskSensor,  "sens",  256U, NULL, 3U, NULL);
    xTaskCreate(vTaskComm,    "comm",  512U, NULL, 2U, NULL);
    xTaskCreate(vTaskUI,      "ui",   1024U, NULL, 1U, NULL);

    vTaskStartScheduler();
    for (;;) {
        /* 调度器启动失败才会到这里 */
    }
}

/* ==================== 任务实现 ==================== */
static void vTaskSensor(void *p_arg)
{
    struct app_sensor_data data;                    /* 本次采样数据 */
    TickType_t last_wake = xTaskGetTickCount();     /* 周期基准 */

    (void)p_arg;
    for (;;) {
        if (app_tem_hum_update() == APP_OK) {
            (void)app_tem_get(&data.temp_c);
            (void)app_humi_get(&data.humi_pct);
            data.tick_ms = app_time_ms_get();
            (void)xQueueSend(g_sensor_queue, &data, 0U);
        }
        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(SAMPLE_PERIOD_MS));
    }
}

static void vTaskControl(void *p_arg)
{
    struct app_sensor_data data;          /* 从队列取出的采样数据 */

    (void)p_arg;
    for (;;) {
        if (xQueueReceive(g_sensor_queue, &data, portMAX_DELAY) == pdTRUE) {
            /* 控制逻辑：阈值/模式 → 执行器输出 */
        }
    }
}

static void vTaskComm(void *p_arg)
{
    (void)p_arg;
    for (;;) {
        /* 通信收发（阻塞在事件/队列上，不忙等） */
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

static void vTaskUI(void *p_arg)
{
    (void)p_arg;
    /* ui_init(); */
    for (;;) {
        /* lv_timer_handler(); */
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}
