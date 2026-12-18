#ifndef __TIM_H__
#define __TIM_H__

#include "stm32f10x.h"

/* study 学习版 PWM（按开发板原理图适配）
 * ---------------------------------------------------------------------------
 * TIM3_CH2 → PA7 → 板上 P14 接口（5V / DIN / DGND，经 D48 电平转换 + R72 上拉），
 * 与整机 WS2812 灯带使用的是同一引脚/通道（整机另加 DMA 做 800kHz 位流编码）。
 * 学习要点：APB1=36MHz 且分频≠1 → 定时器时钟 72MHz；
 *           PWM 频率 = 72M / (ARR+1) / (PSC+1)；占空比 = CCR / (ARR+1)。
 * --------------------------------------------------------------------------- */
#define PWM_TIM        TIM3
#define PWM_TIM_ARR    3599u          /* 20kHz */
#define PWM_TIM_PORT   GPIOA
#define PWM_TIM_PIN    GPIO_Pin_7     /* PA7 = TIM3_CH2 = P14 DIN */

void PWM_Init(void);            /* GPIO + 时基 + CH2 PWM 模式1 */
void PWM_SetCCR(uint32_t ccr);  /* 0 ~ PWM_TIM_ARR */

#endif /* __TIM_H__ */
