/**
 * @file bsp_i2c.h
 * @brief BSP 多实例 I2C 接口模板.
 *
 * 公共头不暴露厂商句柄；实例通过 ID 映射到内部句柄.
 */
#ifndef BSP_I2C_H
#define BSP_I2C_H

#include <stdint.h>
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    BSP_I2C_SENSOR = 0,
    BSP_I2C_EEPROM,
    BSP_I2C_COUNT
} bsp_i2c_id_t;

typedef struct {
    uint32_t speed_hz;
    uint8_t use_software;   /**< 0=硬件 I2C，1=软件 I2C */
} bsp_i2c_cfg_t;

err_t bsp_i2c_init(bsp_i2c_id_t id, const bsp_i2c_cfg_t *p_cfg);
err_t bsp_i2c_init_all(void);
err_t bsp_i2c_write(bsp_i2c_id_t id, uint8_t addr7,
                    const uint8_t *p_data, uint16_t len, uint32_t timeout_ms);
err_t bsp_i2c_read(bsp_i2c_id_t id, uint8_t addr7,
                   uint8_t *p_data, uint16_t len, uint32_t timeout_ms);

#ifdef __cplusplus
}
#endif

#endif /* BSP_I2C_H */
