/**
 * @file fake_bsp.h
 * @brief 小型 Fake BSP 测试夹具（示例；按项目 BSP 接口替换/扩展）.
 *
 * 目的：PC 测试中用可控输入/可观察输出代替真实 UART/GPIO 硬件.
 */
#ifndef FAKE_BSP_H
#define FAKE_BSP_H

#include <stddef.h>
#include <stdint.h>
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

void fake_bsp_reset(void);

/** 设置下一次 fake BSP 操作返回的错误；ERR_OK 表示正常. */
void fake_bsp_set_error(err_t err);

/** 注入“从硬件收到”的数据；超过容量时返回 ERR_OVERFLOW. */
err_t fake_bsp_inject_rx(const uint8_t *p_data, size_t len);

/** 取出并清空已注入的 RX 数据；cap 不足返回 ERR_OUT_OF_RANGE. */
err_t fake_bsp_take_rx(uint8_t *p_out, size_t cap, size_t *p_len);

/** 记录一次“发送给硬件”的数据；超过容量时返回 ERR_OVERFLOW. */
err_t fake_bsp_record_tx(const uint8_t *p_data, size_t len);

/** 读取最近一次 fake BSP 发送的数据；返回实际字节数. */
size_t fake_bsp_read_tx(const uint8_t **pp_data, uint32_t timeout_ms);

#ifdef __cplusplus
}
#endif

#endif /* FAKE_BSP_H */
