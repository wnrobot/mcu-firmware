/**
 * @file gpio.c  (study 学习版，按开发板原理图适配)
 * @brief 输出：PB0/PB1 驱动板载继电器 K3/K2（默认释放）；
 *        输入：PE8（P12 端子 IN_2 网络）上拉输入，低电平触发。
 */
#include "gpio.h"

void gpio_init(void)
{
    GPIO_InitTypeDef gi = {0};

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_GPIOE, ENABLE);

    /* PB0/PB1：继电器 K3/K2 驱动（8050 三极管），推挽输出，上电保持释放 */
    gi.GPIO_Pin   = GPIO_Pin_0 | GPIO_Pin_1;
    gi.GPIO_Mode  = GPIO_Mode_Out_PP;
    gi.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &gi);
    RELAY_K3_OFF();
    RELAY_K2_OFF();

    /* PE8：数字输入（IN_2），上拉输入；外部给低电平即触发 */
    gi.GPIO_Pin   = GPIO_Pin_8;
    gi.GPIO_Mode  = GPIO_Mode_IPU;
    gi.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOE, &gi);
}
