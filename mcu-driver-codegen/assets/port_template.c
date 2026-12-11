/**
 * @file    port_template.c
 * @brief   Port 实现 + 静态工厂（分离模式）
 * @note    只有本文件碰 GPIO/HAL；App 只 include drv_template.h
 */
#include "drv_template.h"
#include "port_template.h"
#include "bsp_pin_map.h"
#include "bsp_gpio.h"

/**
 * @brief 板级 LED 对象（派生体）
 */
struct port_led {
    struct drv_led base;        /* 必须是首成员，便于向上转型 */
    GPIO_TypeDef *port_ptr;     /* 本板端口 */
    uint16_t pin;               /* 本板引脚 */
    uint8_t active_level;       /* 有效电平，1=高 */
};

static struct port_led s_port_led;   /* 静态实例，裸机禁止 malloc */

/**
 * @brief 按有效电平写 LED
 */
static void prv_led_write(struct port_led *p_obj, uint8_t on)
{
    uint8_t level = (on != 0U) ? p_obj->active_level : (uint8_t)(!p_obj->active_level);

    bsp_gpio_write(p_obj->port_ptr, p_obj->pin, level);
}

static void prv_led_on(struct drv_led *p_self)
{
    prv_led_write((struct port_led *)p_self, 1U);
}

static void prv_led_off(struct drv_led *p_self)
{
    prv_led_write((struct port_led *)p_self, 0U);
}

static void prv_led_toggle(struct drv_led *p_self)
{
    struct port_led *p_obj = (struct port_led *)p_self;   /* 向下转型 */
    uint8_t level = bsp_gpio_read(p_obj->port_ptr, p_obj->pin);

    bsp_gpio_write(p_obj->port_ptr, p_obj->pin, (uint8_t)(!level));
}

static const struct drv_led_ops s_led_ops = {
    .on = prv_led_on,
    .off = prv_led_off,
    .toggle = prv_led_toggle,
};

struct drv_led *port_led_create(GPIO_TypeDef *p_port, uint16_t pin, uint8_t active_level)
{
    s_port_led.base.ops_ptr = &s_led_ops;
    s_port_led.port_ptr = p_port;
    s_port_led.pin = pin;
    s_port_led.active_level = active_level;
    return &s_port_led.base;
}
