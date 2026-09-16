/**
 * @file delay.c  (study 学习版)
 * @brief 基于 SysTick 递减计数的裸机延时（无 FreeRTOS 依赖）。
 *        时钟源 HCLK=72MHz；仅使能计数，不使能 SysTick 中断。
 */
#include "delay.h"

static uint32_t fac_us = 0;   /* 1us 对应的 SysTick 计数 */

void delay_init(void)
{
    SysTick_CLKSourceConfig(SysTick_CLKSource_HCLK);   /* HCLK = 72MHz */
    fac_us = SystemCoreClock / 1000000u;               /* = 72 */

    SysTick->LOAD = 0xFFFFFFu;   /* 24bit 最大重载值，足够长延时 */
    SysTick->VAL  = 0;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk; /* 使能计数，关中断 */
}

void delay_us(uint32_t nus)
{
    uint32_t ticks = nus * fac_us;
    uint32_t told  = SysTick->VAL;
    uint32_t tnow, tcnt = 0;
    uint32_t reload = SysTick->LOAD;

    while (1)
    {
        tnow = SysTick->VAL;
        if (tnow != told)
        {
            if (tnow < told)
                tcnt += told - tnow;
            else
                tcnt += reload - tnow + told;   /* 越过重载点 */
            told = tnow;
            if (tcnt >= ticks)
                break;
        }
    }
}

void delay_ms(uint32_t nms)
{
    if (nms == 0u) return;
    while (nms--)
        delay_us(1000u);
}
