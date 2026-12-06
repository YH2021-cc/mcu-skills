/**
 * @file    bsp_delay_dwt.h
 * @brief   硬件延时接口（DWT 循环计数器）
 * @note    禁止软件空循环延时；毫秒级用 SysTick/HAL_Delay 或硬件定时器
 */
#ifndef BSP_DELAY_DWT_H
#define BSP_DELAY_DWT_H

#include <stdint.h>

void bsp_delay_init(void);
void bsp_delay_us(uint32_t us);
void bsp_delay_ms(uint32_t ms);
uint32_t bsp_tick_get(void);

#endif /* BSP_DELAY_DWT_H */
