/**
 * @file bsp_dma.h
 * @brief BSP DMA 多通道接口模板.
 *
 * DMA 通道所有权必须在 bsp/board/bsp_config.h 中显式分配；
 * 不允许 UART/I2C/SPI 隐式共用同一个通道.
 */
#ifndef BSP_DMA_H
#define BSP_DMA_H

#include <stdint.h>
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    BSP_DMA_UART1_TX = 0,
    BSP_DMA_UART1_RX,
    BSP_DMA_SPI1_TX,
    BSP_DMA_SPI1_RX,
    BSP_DMA_ADC1,
    BSP_DMA_COUNT
} bsp_dma_id_t;

typedef struct {
    uint8_t channel;        /**< 具体 MCU 的 DMA 通道号；由板级配置给出 */
    uint8_t irq_priority;
} bsp_dma_cfg_t;

err_t bsp_dma_init(bsp_dma_id_t id, const bsp_dma_cfg_t *p_cfg);
err_t bsp_dma_init_all(void);
err_t bsp_dma_start(bsp_dma_id_t id, const void *p_src, void *p_dst,
                    uint32_t len, uint32_t timeout_ms);
err_t bsp_dma_stop(bsp_dma_id_t id);
err_t bsp_dma_remaining(bsp_dma_id_t id, uint32_t *p_remaining);

#ifdef __cplusplus
}
#endif

#endif /* BSP_DMA_H */
