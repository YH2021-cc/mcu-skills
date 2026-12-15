/**
 * @file bsp_pwm.h
 * @brief BSP 多定时器/多通道 PWM 接口模板.
 */
#ifndef BSP_PWM_H
#define BSP_PWM_H

#include <stdint.h>
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    BSP_PWM_BEEP = 0,
    BSP_PWM_BACKLIGHT,
    BSP_PWM_COUNT
} bsp_pwm_id_t;

typedef struct {
    uint32_t frequency_hz;
    uint16_t duty_permille;   /**< 0..1000 */
} bsp_pwm_cfg_t;

err_t bsp_pwm_init(bsp_pwm_id_t id, const bsp_pwm_cfg_t *p_cfg);
err_t bsp_pwm_init_all(void);
err_t bsp_pwm_start(bsp_pwm_id_t id);
err_t bsp_pwm_stop(bsp_pwm_id_t id);
err_t bsp_pwm_set_duty(bsp_pwm_id_t id, uint16_t duty_permille);
err_t bsp_pwm_set_frequency(bsp_pwm_id_t id, uint32_t frequency_hz);

#ifdef __cplusplus
}
#endif

#endif /* BSP_PWM_H */
