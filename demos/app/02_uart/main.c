/**
 * @file 02_uart/main.c —— 串口接收（RXNE 中断回显）
 * @brief 在 00_blank 轮询发送(printf)基础上，演示串口“收”：
 *        - USART1_IRQHandler(RXNE)：收到一个字节 → 原样回显(echo)并计数；
 *        - main 循环每 1s 打印接收统计。
 * 接线：直接使用**板载 USB-C 口**（板上 CH340G 已把 TXD→PA10、RXD→PA9 接到 USART1），
 *       串口助手 115200 8N1；无需外部 USB-TTL（也可用板上 P3 ISP_PORT 排针引出 PA9/PA10）。
 * 进阶：整机 USART1 用的是 DMA 环形 + IDLE 断帧（见整机 Core/Src/uart.c 与
 *       stm32f10x_it.c），本示例先把“中断逐字节收”这第一步跑通。
 */
#include <stdio.h>

#include "delay.h"
#include "gpio.h"
#include "uart.h"

/* 接收计数：在 ISR 中累加，主循环只读（学习用，未做原子保护） */
volatile uint32_t g_rx_cnt = 0;

void SysTick_Handler(void) { }

/* RXNE 中断：收 1 字节 → 回显 */
void USART1_IRQHandler(void)
{
    if (USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
    {
        uint8_t ch = (uint8_t)USART_ReceiveData(USART1);
        uart1_send_byte(ch);      /* 回显 */
        g_rx_cnt++;
    }
}

int main(void)
{
    uint32_t loop = 0;
    NVIC_InitTypeDef nvic = {0};

    delay_init();
    gpio_init();
    uart1_init();

    /* 开 USART1 RXNE 中断（抢占优先级 2，组4 下无需子优先级） */
    nvic.NVIC_IRQChannel = USART1_IRQn;
    nvic.NVIC_IRQChannelPreemptionPriority = 2;
    nvic.NVIC_IRQChannelSubPriority = 0;
    nvic.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&nvic);
    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);

    printf("\r\n[02_uart] RXNE echo demo.  Type something, it echoes back.\r\n");

    while (1)
    {
        if ((loop % 100) == 0)             /* 每 1s */
        {
            printf("[02_uart] loop=%lu  rx_bytes=%lu\r\n",
                   (unsigned long)loop, (unsigned long)g_rx_cnt);
            OUT_TOGGLE();   /* 每秒翻转继电器 K3 作运行指示（嫌吵可注释掉） */
        }
        loop++;
        delay_ms(10);
    }
}
