/**
 * @file    port_template.h
 * @brief   Port 工厂声明（分离模式）
 * @note    只有 Port .c 允许出现 GPIO_TypeDef；本头只声明工厂，App 可直接 include
 */
#ifndef PORT_TEMPLATE_H
#define PORT_TEMPLATE_H

struct drv_led;

/* 工厂内部读 Port/port_pin_map.h，App 不需要引脚宏 */
struct drv_led *port_led_create(void);

#endif /* PORT_TEMPLATE_H */
