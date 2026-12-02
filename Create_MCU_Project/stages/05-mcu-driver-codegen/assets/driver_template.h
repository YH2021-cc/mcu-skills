/**
 * @file    bsp_module.h
 * @brief   [模块名] 驱动头文件
 * @author  [作者]
 * @date    [YYYY-MM-DD]
 * @version 1.0.0
 * @note    基于 [HAL/StdPeriph] 库；引脚见 BSP/bsp_pin_map.h
 */
#ifndef BSP_MODULE_H
#define BSP_MODULE_H

#include <stdint.h>
#include "bsp_common.h"   /* bsp_status_t */
#include "bsp_pin_map.h"  /* 引脚宏统一在 BSP 层 */

/* ==================== 类型定义（结构体不 typedef） ==================== */
/**
 * @brief [模块] 采样数据
 */
struct module_data {
    float value;        /* [含义]，单位 [单位] */
    uint32_t tick_ms;   /* 采样时间戳，单位 ms */
};

/* ==================== 对外接口 ==================== */

/**
 * @brief  初始化 [模块]
 * @retval bsp_status_t
 * @retval BSP_OK     成功
 * @retval BSP_ERR_IO 初始化失败
 */
bsp_status_t module_init(void);

/**
 * @brief  读取一次数据
 * @param  p_out 输出数据指针
 * @retval BSP_OK          成功
 * @retval BSP_ERR_TIMEOUT 无响应
 * @retval BSP_ERR_CRC     校验失败
 * @note   [时序/周期要求]
 */
bsp_status_t module_data_read(struct module_data *p_out);

/**
 * @brief  [控制类接口，按需保留]
 * @param  value [含义/范围]
 */
void module_value_set(uint16_t value);

#endif /* BSP_MODULE_H */
