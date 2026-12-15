/**
 * @file    bsp_uart.h
 * @brief   BSP 多实例 UART 统一接口示例
 * @details 同一类外设只生成一套 bsp_uart.c/h，通过 ID 映射到多个实例/句柄。
 *          生成位置：bsp/bsp_uart.h；公开头只 include common/err.h，
 *          不出现 HAL/StdPeriph 句柄；实现内部映射厂商状态到 err_t。
 */
#ifndef BSP_UART_H
#define BSP_UART_H

#include <stdint.h>
#include "err.h"

typedef enum {
    BSP_UART_DEBUG = 0,   /**< 调试串口 */
    BSP_UART_MODULE,      /**< 通信模块 */
    BSP_UART_RS485,       /**< RS485 */
    BSP_UART_COUNT        /**< 实例数量 */
} bsp_uart_id_t;

typedef struct {
    uint32_t baudrate;    /**< 波特率 */
    uint8_t  tx_dma_id;   /**< TX DMA 通道 ID；0xFF 表示不使用 */
    uint8_t  rx_dma_id;   /**< RX DMA 通道 ID；0xFF 表示不使用 */
} bsp_uart_cfg_t;

typedef void (*bsp_uart_rx_cb_t)(void *p_ctx, const uint8_t *p_data, uint16_t len);

err_t bsp_uart_init(bsp_uart_id_t id, const bsp_uart_cfg_t *p_cfg);
err_t bsp_uart_init_all(void);
err_t bsp_uart_transmit(bsp_uart_id_t id, const uint8_t *p_data,
                        uint16_t len, uint32_t timeout_ms);
err_t bsp_uart_receive(bsp_uart_id_t id, uint8_t *p_data,
                       uint16_t len, uint32_t timeout_ms);
err_t bsp_uart_register_rx_cb(bsp_uart_id_t id, bsp_uart_rx_cb_t p_cb, void *p_ctx);

#endif /* BSP_UART_H */
