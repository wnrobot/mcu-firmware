/**
 * @file 00_blank/main.c —— 最小闭环骨架（按开发板原理图适配）
 * @brief 演示：时钟(delay) + GPIO(输出) + USART1(printf)。
 *        板上没有用户 LED，本示例用**板载继电器 K3(PB0)** 做“看得见/听得见”的输出指示：
 *        每 1s 吸合 → 释放一次（板上对应指示 LED 亮灭，并可听到轻微“咔嗒”声）。
 *        串口直接使用**板载 USB-C 口**（CH340G → USART1，PA10/PA9），115200 8N1。
 * 接线：USB-C 线连 PC；无需其它外设。如不想让继电器频繁动作，可把 OUT_* 宏改到空闲 GPIO。
 */
#include <stdio.h>

#include "delay.h"
#include "gpio.h"
#include "uart.h"

/* SysTick 中断未使能；保留空处理以免误使能时陷入 startup 默认死循环 */
void SysTick_Handler(void) { }

int main(void)
{
    uint32_t cnt = 0;

    delay_init();   /* SysTick 72MHz 计数 */
    gpio_init();    /* PB0/PB1 继电器输出(默认释放) + PE8 上拉输入 */
    uart1_init();   /* 板载 USB-C：PA9/PA10，115200 8N1 */

    printf("\r\n[00_blank] study skeleton on STM32F103VE @72MHz\r\n");
    printf("          output = relay K3 (PB0), serial = on-board USB-C\r\n");

    while (1)
    {
        OUT_ON();
        printf("[00_blank] tick=%lu  (relay K3 ON)\r\n", (unsigned long)cnt);
        delay_ms(500);

        OUT_OFF();
        delay_ms(500);

        cnt++;
    }
}
