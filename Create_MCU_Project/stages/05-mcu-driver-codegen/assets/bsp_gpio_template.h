/**
 * @file bsp_gpio.h
 * @brief BSP GPIO 资源 ID 接口模板.
 *
 * 驱动只保存 bsp_pin_id_t，不出现 GPIOA/GPIO_PIN_x；
 * 引脚 ID 到实际端口/引脚的映射在 bsp/board/bsp_pin_map.h.
 */
#ifndef BSP_GPIO_H
#define BSP_GPIO_H

#include <stdint.h>
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    BSP_PIN_LED = 0,
    BSP_PIN_KEY1,
    BSP_PIN_DHT11,
    BSP_PIN_COUNT
} bsp_pin_id_t;

typedef enum {
    BSP_GPIO_MODE_INPUT = 0,
    BSP_GPIO_MODE_INPUT_PULLUP,
    BSP_GPIO_MODE_OUTPUT_PP,
    BSP_GPIO_MODE_OUTPUT_OD
} bsp_gpio_mode_t;

err_t bsp_gpio_init(bsp_pin_id_t id, bsp_gpio_mode_t mode);
err_t bsp_gpio_init_all(void);
err_t bsp_gpio_write(bsp_pin_id_t id, uint8_t level);
err_t bsp_gpio_read(bsp_pin_id_t id, uint8_t *p_level);

#ifdef __cplusplus
}
#endif

#endif /* BSP_GPIO_H */
