/**
 * @file    app_main.c
 * @brief   FreeRTOS 应用入口：创建队列/互斥/任务
 * @author  [作者]
 * @date    [YYYY-MM-DD]
 * @note    任务优先级：控制 > 传感 > 通信 > UI
 */
#include "app_main.h"
#include "app_config.h"   /* 业务参数（不放引脚） */
#include "bsp_usart.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"

/* ==================== 全局句柄 ==================== */
QueueHandle_t     g_sensor_queue;   /* 传感器数据队列（传 struct sensor_data） */
SemaphoreHandle_t g_i2c_mutex;      /* I2C 总线互斥，保护多器件访问 */

/* ==================== 任务声明 ==================== */
static void vTaskControl(void *p_arg);
static void vTaskSensor(void *p_arg);
static void vTaskComm(void *p_arg);
static void vTaskUI(void *p_arg);

/* ==================== 入口 ==================== */
void app_main(void)
{
    bsp_usart_init();

    g_sensor_queue = xQueueCreate(8, sizeof(struct sensor_data));
    g_i2c_mutex    = xSemaphoreCreateMutex();

    xTaskCreate(vTaskControl, "ctrl",  256, NULL, 4, NULL);
    xTaskCreate(vTaskSensor,  "sens",  256, NULL, 3, NULL);
    xTaskCreate(vTaskComm,    "comm",  512, NULL, 2, NULL);
    xTaskCreate(vTaskUI,      "ui",   1024, NULL, 1, NULL);

    vTaskStartScheduler();
    for (;;) {
        /* 调度器启动失败才会到这里 */
    }
}

/* ==================== 任务实现 ==================== */
static void vTaskSensor(void *p_arg)
{
    struct sensor_data data;          /* 本次采样数据 */
    TickType_t last_wake = xTaskGetTickCount();   /* 周期基准 */

    (void)p_arg;
    for (;;) {
        if (dht11_temp_humi_read(&data) == BSP_OK) {
            data.tick_ms = HAL_GetTick();
            xQueueSend(g_sensor_queue, &data, 0);
        }
        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(SAMPLE_PERIOD_MS));
    }
}

static void vTaskControl(void *p_arg)
{
    struct sensor_data data;          /* 从队列取出的采样数据 */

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
