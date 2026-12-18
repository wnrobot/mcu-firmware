/**
 * @file 04_pwm/main.c —— TIM PWM 呼吸灯
 * @brief TIM3_CH2(PA7，板上 P14 接口 DIN) 输出 20kHz PWM，main 中按三角波渐变 CCR
 *        （0 → ARR → 0），LED 亮度由暗到亮再到暗（呼吸效果）。
 * 接线：板上 P14 接口 = 5V / DIN(PA7) / DGND（DIN 经 D48 电平转换 + R72 上拉）：
 *   - 看波形：示波器/逻辑分析仪接 PA7（P14 的 DIN 针）—— 20kHz、脉宽随时间变化；
 *   - 看亮度：LED 串 220Ω~1kΩ 接在 DIN 与 GND 之间（或 DIN 与 5V 之间，注意极性/反相）；
 *   - 注意：本示例是普通 PWM，**不能**直接点亮 WS2812 灯带（灯带需 800kHz 位流编码，
 *     见整机 Core/Src/tim.c：TIM3_CH2 + PA7 + DMA；两者共用同一引脚/通道）。
 */
#include <stdio.h>

#include "delay.h"
#include "gpio.h"
#include "uart.h"
#include "tim.h"

void SysTick_Handler(void) { }

int main(void)
{
    uint32_t ccr = 0;
    int32_t step = 8;                 /* 每 5ms 变化量 → 一次呼吸约 2.2s */
    uint32_t loop = 0;

    delay_init();
    gpio_init();                      /* PB0 LED（独立闪烁指示运行） */
    uart1_init();
    PWM_Init();

    printf("\r\n[04_pwm] TIM3_CH2(PA7 / on-board P14) 20kHz breathing LED\r\n");

    while (1)
    {
        PWM_SetCCR(ccr);

        ccr += (uint32_t)step;
        if (ccr >= PWM_TIM_ARR) { ccr = PWM_TIM_ARR; step = -8; }
        else if (ccr == 0u)     { step = 8; }

        if ((loop % 200) == 0)        /* 每 ~1s */
        {
            printf("[04_pwm] ccr=%lu  duty=%lu%%\r\n",
                   (unsigned long)ccr, (unsigned long)(ccr * 100u / PWM_TIM_ARR));
            OUT_TOGGLE();   /* 每秒翻转继电器 K3 作运行指示（嫌吵可注释掉） */
        }
        loop++;
        delay_ms(5);
    }
}
