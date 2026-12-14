/**
 * @file    drv_template.h
 * @brief   旧 Driver 接口模板（兼容参考）
 * @note    新产品默认用 driver_handle_template.c/h；Port=BSP，Driver=板外芯片
 */
#ifndef DRV_TEMPLATE_H
#define DRV_TEMPLATE_H

#include <stdint.h>

struct drv_led;

/**
 * @brief LED 能力操作表
 */
struct drv_led_ops {
    void (*on)(struct drv_led *p_self);
    void (*off)(struct drv_led *p_self);
    void (*toggle)(struct drv_led *p_self);
};

/**
 * @brief LED 抽象对象
 */
struct drv_led {
    const struct drv_led_ops *ops_ptr;   /* 虚表 */
};

static inline void drv_led_on(struct drv_led *p_self)
{
    if ((p_self != 0) && (p_self->ops_ptr != 0) && (p_self->ops_ptr->on != 0)) {
        p_self->ops_ptr->on(p_self);
    }
}

static inline void drv_led_off(struct drv_led *p_self)
{
    if ((p_self != 0) && (p_self->ops_ptr != 0) && (p_self->ops_ptr->off != 0)) {
        p_self->ops_ptr->off(p_self);
    }
}

static inline void drv_led_toggle(struct drv_led *p_self)
{
    if ((p_self != 0) && (p_self->ops_ptr != 0) && (p_self->ops_ptr->toggle != 0)) {
        p_self->ops_ptr->toggle(p_self);
    }
}

#endif /* DRV_TEMPLATE_H */
