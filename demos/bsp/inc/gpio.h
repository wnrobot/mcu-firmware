#ifndef __GPIO_H__
#define __GPIO_H__

#include "stm32f10x.h"

/* study 学习版 GPIO（已按开发板原理图适配）
 * ---------------------------------------------------------------------------
 * 板上没有“用户 LED / 用户按键”，因此本组示例用板上真实资源做输入/输出：
 *   - 输出：PB1→继电器 K2、PB0→继电器 K3（8050 驱动，高电平吸合，带指示 LED）；
 *   - 输入：P12 端子的 IN_2 网络（MCU 侧 PE8，经 LVT-214 + 1K/10K 调理，低电平触发）；
 *   - 注意：板上唯一按键 K1 是复位键(NRST)，不能当用户按键使用。
 * 如需外接 LED：把 OUT_* 宏改到任意空闲 GPIO（如 P8 排针的 PC10/PC11）即可。
 * --------------------------------------------------------------------------- */

/* 继电器输出（高电平吸合；上电默认释放=低电平） */
#define RELAY_K2_PORT   GPIOB
#define RELAY_K2_PIN    GPIO_Pin_1
#define RELAY_K3_PORT   GPIOB
#define RELAY_K3_PIN    GPIO_Pin_0

#define RELAY_K2_ON()   GPIO_SetBits(RELAY_K2_PORT, RELAY_K2_PIN)
#define RELAY_K2_OFF()  GPIO_ResetBits(RELAY_K2_PORT, RELAY_K2_PIN)
#define RELAY_K3_ON()   GPIO_SetBits(RELAY_K3_PORT, RELAY_K3_PIN)
#define RELAY_K3_OFF()  GPIO_ResetBits(RELAY_K3_PORT, RELAY_K3_PIN)

/* 本组示例统一用 K3(PB0) 作为“输出”指示 */
#define OUT_ON()        RELAY_K3_ON()
#define OUT_OFF()       RELAY_K3_OFF()
#define OUT_TOGGLE()    (RELAY_K3_PORT->ODR ^= RELAY_K3_PIN)

/* 数字输入：PE8（P12 端子 IN_2 网络），低电平=触发（与整机 PE8“限位”语义一致） */
#define KEY_GPIO_PORT   GPIOE
#define KEY_GPIO_PIN    GPIO_Pin_8
#define KEY_PRESSED()   (GPIO_ReadInputDataBit(KEY_GPIO_PORT, KEY_GPIO_PIN) == Bit_RESET)

void gpio_init(void);   /* PB0/PB1 继电器输出(默认释放) + PE8 上拉输入 */

#endif /* __GPIO_H__ */
