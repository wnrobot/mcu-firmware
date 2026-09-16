/**
 * @file 01_gpio/main.c —— GPIO 输入/输出（按开发板原理图适配）
 * @brief 输入：**PE8**（板上 P12 端子的 IN_2 网络，经 LVT-214 + 1K/10K 调理），低电平=触发；
 *        输出：**PB0 继电器 K3**（吸合时有指示 LED 与轻微“咔嗒”声）。
 * 现象：IN_2 变低 → 继电器吸合 + 串口打印；恢复 → 释放；每秒打印一次输入电平。
 * 说明：
 *   - 板上没有用户按键（唯一按键 K1 是复位键），因此用数字输入通道 IN_2；
 *   - 触发方式二选一：① 按整机方式给 IN_2 端子 24V 输入信号；
 *                     ② 手边无 24V 源时，用杜邦线把 IN_2 与 IN_COM/GND 短接验证（先对丝印确认）。
 */
#include <stdio.h>

#include "delay.h"
#include "gpio.h"
#include "uart.h"

void SysTick_Handler(void) { }

int main(void)
{
    uint32_t loop = 0;
    int last_key = -1;

    delay_init();
    gpio_init();   /* PB0/PB1 继电器输出 + PE8 上拉输入 */
    uart1_init();  /* 板载 USB-C */

    printf("\r\n[01_gpio] GPIO demo: IN_2 (PE8) -> relay K3 (PB0)\r\n");

    while (1)
    {
        int key = KEY_PRESSED() ? 1 : 0;    /* PE8 读到低电平=触发 */

        if (key != last_key)                /* 边沿打印：状态变化 */
        {
            last_key = key;
            if (key)
            {
                OUT_ON();
                printf("[01_gpio] IN_2 active  -> relay K3 ON\r\n");
            }
            else
            {
                OUT_OFF();
                printf("[01_gpio] IN_2 release -> relay K3 OFF\r\n");
            }
        }

        if ((loop % 100) == 0)              /* 1s 心跳（100 × 10ms） */
            printf("[01_gpio] loop=%lu  pe8_level=%d\r\n",
                   (unsigned long)loop, key);

        loop++;
        delay_ms(10);
    }
}
