/**
 * @file bsp_pin_map.h
 * @brief BSP 引脚映模板（CubeMX 风格分开别名）.
 *
 * 只允许 BSP 内部/板级配置包含本文件；app/drivers 通过 BSP 资源 ID 访问.
 * 实际引脚必须来自硬件搭建文档，不要在这里擅自改脚.
 */
#ifndef BSP_PIN_MAP_H
#define BSP_PIN_MAP_H

/* 示例：若使用 STM32 HAL，引入芯片头；其他平台按实际替换 */
/* #include "stm32f1xx_hal.h" */

/* 板载 LED */
#define BSP_LED_GPIO_PORT        GPIOA
#define BSP_LED_GPIO_PIN         GPIO_PIN_5

/* 板载按键 */
#define BSP_KEY1_GPIO_PORT       GPIOA
#define BSP_KEY1_GPIO_PIN        GPIO_PIN_0

/* UART 实例的引脚别名：与 bsp_uart_id_t 一一对应 */
#define BSP_UART_DEBUG_TX_PORT   GPIOA
#define BSP_UART_DEBUG_TX_PIN    GPIO_PIN_9
#define BSP_UART_DEBUG_RX_PORT   GPIOA
#define BSP_UART_DEBUG_RX_PIN    GPIO_PIN_10

/* 板外器件通过 GPIO 资源 ID 访问，不直接包含这些宏 */
#define BSP_DHT11_GPIO_PORT      GPIOB
#define BSP_DHT11_GPIO_PIN       GPIO_PIN_12

#endif /* BSP_PIN_MAP_H */
