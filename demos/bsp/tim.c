/**
 * @file tim.c  (study 学习版，按开发板原理图适配)
 * @brief TIM3_CH2(PA7) PWM 输出 20kHz → 板上 P14 接口（灯带/LED）。
 */
#include "tim.h"

void PWM_Init(void)
{
    GPIO_InitTypeDef gi = {0};
    TIM_TimeBaseInitTypeDef tb = {0};
    TIM_OCInitTypeDef oc = {0};

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);

    /* PA7 = TIM3_CH2（默认映射），复用推挽 */
    gi.GPIO_Pin   = PWM_TIM_PIN;
    gi.GPIO_Mode  = GPIO_Mode_AF_PP;
    gi.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(PWM_TIM_PORT, &gi);

    /* 时基：72MHz / (0+1) / (3599+1) = 20kHz */
    tb.TIM_Prescaler = 0;
    tb.TIM_CounterMode = TIM_CounterMode_Up;
    tb.TIM_Period = PWM_TIM_ARR;
    tb.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInit(PWM_TIM, &tb);

    /* CH2：PWM 模式1，输出使能，初始占空比 0 */
    oc.TIM_OCMode = TIM_OCMode_PWM1;
    oc.TIM_OutputState = TIM_OutputState_Enable;
    oc.TIM_Pulse = 0;
    oc.TIM_OCPolarity = TIM_OCPolarity_High;
    TIM_OC2Init(PWM_TIM, &oc);
    TIM_OC2PreloadConfig(PWM_TIM, TIM_OCPreload_Enable);

    TIM_Cmd(PWM_TIM, ENABLE);
}

void PWM_SetCCR(uint32_t ccr)
{
    if (ccr > PWM_TIM_ARR)
        ccr = PWM_TIM_ARR;
    TIM_SetCompare2(PWM_TIM, ccr);   /* 改 CCR2 即改占空比 */
}
