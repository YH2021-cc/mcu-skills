/**
 * @file    port_template.h
 * @brief   Port 工厂声明（分离模式）
 * @note    只有本头文件允许出现 GPIO_TypeDef；App 调工厂但只使用 drv_led_t
 */
#ifndef PORT_TEMPLATE_H
#define PORT_TEMPLATE_H

#include "bsp_pin_map.h"

struct drv_led;

struct drv_led *port_led_create(GPIO_TypeDef *p_port, uint16_t pin, uint8_t active_level);

#endif /* PORT_TEMPLATE_H */
