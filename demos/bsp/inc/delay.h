#ifndef __DELAY_H__
#define __DELAY_H__

#include "stm32f10x.h"

/* study 学习版延时：基于 SysTick 递减计数，不依赖 FreeRTOS。
 * 注意：本实现不使能 SysTick 中断（由 app 自行提供空 SysTick_Handler 即可）。 */

void delay_init(void);
void delay_us(uint32_t nus);
void delay_ms(uint32_t nms);

#endif /* __DELAY_H__ */
