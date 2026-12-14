/**
 * @file    driver_handle_template.h
 * @brief   板外芯片驱动句柄模板（状态由调用方持有）
 * @note    驱动 .c 不写 static 实例状态；实例放 App/Port
 */
#ifndef DRIVER_HANDLE_TEMPLATE_H
#define DRIVER_HANDLE_TEMPLATE_H

#include <stdint.h>
#include "drv_common.h"

struct port_i2c;   /* Port 的总线接口 */

/**
 * @brief 器件实例
 */
struct drv_example {
    struct port_i2c *bus_ptr;   /* 总线对象 */
    uint8_t addr7;              /* 7 位地址 */
    uint8_t is_ready;           /* 1=初始化完成 */
};

port_status_t drv_example_init(struct drv_example *p_dev, struct port_i2c *p_bus, uint8_t addr7);
port_status_t drv_example_read(struct drv_example *p_dev, uint8_t *p_data);

#endif /* DRIVER_HANDLE_TEMPLATE_H */
