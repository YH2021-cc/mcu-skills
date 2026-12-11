/**
 * @file    port_delay_dwt.h
 * @brief   硬件延时接口（DWT 循环计数器）
 * @note    禁止软件空循环延时；毫秒级用 SysTick/HAL_Delay 或硬件定时器
 */
#ifndef PORT_DELAY_DWT_H
#define PORT_DELAY_DWT_H

#include <stdint.h>

void port_delay_init(void);
void port_delay_us(uint32_t us);
void port_delay_ms(uint32_t ms);
uint32_t port_tick_get(void);

#endif /* PORT_DELAY_DWT_H */
