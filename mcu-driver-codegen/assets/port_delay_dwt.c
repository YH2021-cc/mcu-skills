/**
 * @file    port_delay_dwt.c
 * @brief   硬件延时实现（DWT CYCCNT + SysTick/HAL_Delay）
 * @note    只做 Port 层硬件延时；器件位时序用 port_delay_us()
 * @note    StdPeriph 工程：port_delay_ms() 改成 SysTick 计数或 TIM 定时
 */
#include "port_delay_dwt.h"
#include "stm32f1xx_hal.h"

void port_delay_init(void)
{
    /* 使能 DWT 循环计数器（Cortex-M3 需先开 TRCENA） */
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0U;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

void port_delay_us(uint32_t us)
{
    uint32_t start_cycles = DWT->CYCCNT;                       /* 起始周期 */
    uint32_t need_cycles = us * (SystemCoreClock / 1000000U);   /* 需要的周期数 */

    while ((DWT->CYCCNT - start_cycles) < need_cycles) {
        /* 空循环体：等待硬件计数器，不是软件校准延时 */
    }
}

void port_delay_ms(uint32_t ms)
{
#if defined(USE_HAL_DRIVER)
    HAL_Delay(ms);   /* SysTick 硬件计时 */
#else
    uint32_t i;      /* 毫秒计数 */

    for (i = 0U; i < ms; i++) {
        port_delay_us(1000U);   /* 每毫秒仍走 DWT 硬件计数 */
    }
#endif
}

uint32_t port_tick_get(void)
{
#if defined(USE_HAL_DRIVER)
    return HAL_GetTick();
#else
    return 0U;   /* StdPeriph：改用 SysTick 计数或 TIM 时基 */
#endif
}
