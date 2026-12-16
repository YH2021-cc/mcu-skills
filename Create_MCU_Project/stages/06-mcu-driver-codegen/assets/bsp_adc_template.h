/**
 * @file bsp_adc.h
 * @brief BSP 多实例 ADC 接口模板.
 */
#ifndef BSP_ADC_H
#define BSP_ADC_H

#include <stdint.h>
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    BSP_ADC_VBAT = 0,
    BSP_ADC_TEMP,
    BSP_ADC_COUNT
} bsp_adc_id_t;

typedef enum {
    BSP_ADC_MODE_POLL = 0,
    BSP_ADC_MODE_IT,
    BSP_ADC_MODE_DMA
} bsp_adc_mode_t;

typedef struct {
    uint8_t channel;
    uint8_t resolution_bits;
    bsp_adc_mode_t mode;
    uint8_t dma_id;          /**< 0xFF = 不使用 DMA */
} bsp_adc_cfg_t;

typedef void (*bsp_adc_done_cb_t)(bsp_adc_id_t id, uint16_t value, void *p_ctx);

err_t bsp_adc_init(bsp_adc_id_t id, const bsp_adc_cfg_t *p_cfg);
err_t bsp_adc_init_all(void);
err_t bsp_adc_start(bsp_adc_id_t id);
err_t bsp_adc_read(bsp_adc_id_t id, uint16_t *p_value, uint32_t timeout_ms);
err_t bsp_adc_register_cb(bsp_adc_id_t id, bsp_adc_done_cb_t cb, void *p_ctx);

#ifdef __cplusplus
}
#endif

#endif /* BSP_ADC_H */
