/**
 * @file bsp_tim.h
 * @brief BSP 多定时器接口模板.
 */
#ifndef BSP_TIM_H
#define BSP_TIM_H

#include <stdint.h>
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    BSP_TIM_TICK = 0,
    BSP_TIM_MEASURE,
    BSP_TIM_COUNT
} bsp_tim_id_t;

typedef struct {
    uint32_t period_us;
    uint8_t auto_reload;
} bsp_tim_cfg_t;

typedef void (*bsp_tim_irq_cb_t)(bsp_tim_id_t id, void *p_ctx);

err_t bsp_tim_init(bsp_tim_id_t id, const bsp_tim_cfg_t *p_cfg);
err_t bsp_tim_init_all(void);
err_t bsp_tim_start(bsp_tim_id_t id);
err_t bsp_tim_stop(bsp_tim_id_t id);
err_t bsp_tim_register_cb(bsp_tim_id_t id, bsp_tim_irq_cb_t cb, void *p_ctx);
err_t bsp_tim_elapsed_us(bsp_tim_id_t id, uint32_t *p_elapsed_us);

#ifdef __cplusplus
}
#endif

#endif /* BSP_TIM_H */
