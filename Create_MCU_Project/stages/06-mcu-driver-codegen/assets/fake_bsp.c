/**
 * @file fake_bsp.c
 * @brief 小型 Fake BSP 测试夹具实现（示例）.
 */
#include <string.h>
#include "fake_bsp.h"

#define FAKE_BSP_RX_SIZE 64U
#define FAKE_BSP_TX_SIZE 64U

static uint8_t s_rx[FAKE_BSP_RX_SIZE];
static size_t s_rx_count;
static uint8_t s_tx[FAKE_BSP_TX_SIZE];
static size_t s_tx_count;
static err_t s_error;

void fake_bsp_reset(void)
{
    (void)memset(s_rx, 0, sizeof(s_rx));
    (void)memset(s_tx, 0, sizeof(s_tx));
    s_rx_count = 0U;
    s_tx_count = 0U;
    s_error = ERR_OK;
}

void fake_bsp_set_error(err_t err)
{
    s_error = err;
}

err_t fake_bsp_inject_rx(const uint8_t *p_data, size_t len)
{
    if ((p_data == NULL) || (len == 0U)) {
        return ERR_INVALID_PARAM;
    }
    if ((s_rx_count + len) > FAKE_BSP_RX_SIZE) {
        return ERR_OVERFLOW;
    }
    (void)memcpy(&s_rx[s_rx_count], p_data, len);
    s_rx_count += len;
    return s_error;
}

err_t fake_bsp_take_rx(uint8_t *p_out, size_t cap, size_t *p_len)
{
    if ((p_out == NULL) || (p_len == NULL)) {
        return ERR_NULL_PTR;
    }
    if (s_rx_count == 0U) {
        *p_len = 0U;
        return ERR_QUEUE_EMPTY;
    }
    if (cap < s_rx_count) {
        return ERR_OUT_OF_RANGE;
    }
    (void)memcpy(p_out, s_rx, s_rx_count);
    *p_len = s_rx_count;
    s_rx_count = 0U;
    return ERR_OK;
}

err_t fake_bsp_record_tx(const uint8_t *p_data, size_t len)
{
    if ((p_data == NULL) || (len == 0U)) {
        return ERR_INVALID_PARAM;
    }
    if ((s_tx_count + len) > FAKE_BSP_TX_SIZE) {
        return ERR_OVERFLOW;
    }
    (void)memcpy(&s_tx[s_tx_count], p_data, len);
    s_tx_count += len;
    return s_error;
}

size_t fake_bsp_read_tx(const uint8_t **pp_data, uint32_t timeout_ms)
{
    (void)timeout_ms;
    if (pp_data == NULL) {
        return 0U;
    }
    *pp_data = s_tx;
    return s_tx_count;
}
