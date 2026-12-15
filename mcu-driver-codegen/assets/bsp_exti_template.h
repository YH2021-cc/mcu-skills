/**
 * @file bsp_exti.h
 * @brief BSP 多外部中断接口模板.
 *
 * 消抖/业务判断在 app/middleware；BSP 只负责引脚/触发边沿/NVIC 和回调.
 */
#ifndef BSP_EXTI_H
#define BSP_EXTI_H

#include <stdint.h>
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    BSP_EXTI_KEY1 = 0,
    BSP_EXTI_CHARGER,
    BSP_EXTI_COUNT
} bsp_exti_id_t;

typedef enum {
    BSP_EXTI_TRIGGER_RISING = 0,
    BSP_EXTI_TRIGGER_FALLING,
    BSP_EXTI_TRIGGER_BOTH
} bsp_exti_trigger_t;

typedef void (*bsp_exti_cb_t)(bsp_exti_id_t id, void *p_ctx);

typedef struct {
    bsp_exti_trigger_t trigger;
} bsp_exti_cfg_t;

err_t bsp_exti_init(bsp_exti_id_t id, const bsp_exti_cfg_t *p_cfg);
err_t bsp_exti_init_all(void);
err_t bsp_exti_enable(bsp_exti_id_t id);
err_t bsp_exti_disable(bsp_exti_id_t id);
err_t bsp_exti_register_cb(bsp_exti_id_t id, bsp_exti_cb_t cb, void *p_ctx);

#ifdef __cplusplus
}
#endif

#endif /* BSP_EXTI_H */
