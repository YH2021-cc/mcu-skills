/**
 * @file bsp_spi.h
 * @brief BSP 多实例 SPI 接口模板.
 */
#ifndef BSP_SPI_H
#define BSP_SPI_H

#include <stdint.h>
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    BSP_SPI_FLASH = 0,
    BSP_SPI_DISPLAY,
    BSP_SPI_COUNT
} bsp_spi_id_t;

typedef struct {
    uint32_t clock_hz;
    uint8_t mode;           /**< CPOL/CPHA 组合，按 MCU 手册编码 */
    uint8_t tx_dma_id;      /**< 0xFF = 不使用 DMA */
    uint8_t rx_dma_id;
} bsp_spi_cfg_t;

err_t bsp_spi_init(bsp_spi_id_t id, const bsp_spi_cfg_t *p_cfg);
err_t bsp_spi_init_all(void);
err_t bsp_spi_transfer(bsp_spi_id_t id, const uint8_t *p_tx, uint8_t *p_rx,
                       uint16_t len, uint32_t timeout_ms);

#ifdef __cplusplus
}
#endif

#endif /* BSP_SPI_H */
