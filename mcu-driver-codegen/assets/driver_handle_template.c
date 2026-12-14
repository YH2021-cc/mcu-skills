/**
 * @file    driver_handle_template.c
 * @brief   板外芯片驱动句柄模板
 * @note    只调用 Port 总线/延时；不 include HAL/引脚
 */
#include "driver_handle_template.h"

port_status_t drv_example_init(struct drv_example *p_dev, struct port_i2c *p_bus, uint8_t addr7)
{
    if ((p_dev == 0) || (p_bus == 0)) {
        return PORT_ERR_PARAM;
    }
    p_dev->bus_ptr = p_bus;
    p_dev->addr7 = addr7;
    p_dev->is_ready = 1U;
    return PORT_OK;
}

port_status_t drv_example_read(struct drv_example *p_dev, uint8_t *p_data)
{
    if ((p_dev == 0) || (p_data == 0)) {
        return PORT_ERR_PARAM;
    }
    if (p_dev->is_ready == 0U) {
        return PORT_ERR_NOT_READY;
    }
    /* 示例：调用 Port 总线接口，按实际 port_i2c.h 替换 */
    (void)p_dev->bus_ptr;
    (void)p_data;
    return PORT_OK;
}
