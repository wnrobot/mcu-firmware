/**
 * @file uart.c  (study 学习版，裁剪自整机 Core/Src/uart.c)
 * @brief USART1 115200 8N1：轮询发送 + printf 重定向（fputc）。
 *        收方向在 02_uart 课程中补充 RXNE/IDLE/DMA。
 */
#include "uart.h"

#include <stdio.h>

void uart1_init(void)
{
    GPIO_InitTypeDef  gi = {0};
    USART_InitTypeDef us = {0};

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_USART1, ENABLE);

    /* PA9=TX 复用推挽，PA10=RX 浮空输入 */
    gi.GPIO_Pin  = GPIO_Pin_9;
    gi.GPIO_Mode = GPIO_Mode_AF_PP;
    gi.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &gi);

    gi.GPIO_Pin  = GPIO_Pin_10;
    gi.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &gi);

    us.USART_BaudRate            = 115200;
    us.USART_WordLength          = USART_WordLength_8b;
    us.USART_StopBits            = USART_StopBits_1;
    us.USART_Parity              = USART_Parity_No;
    us.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    us.USART_Mode                = USART_Mode_Rx | USART_Mode_Tx;
    USART_Init(USART1, &us);

    USART_Cmd(USART1, ENABLE);
}

void uart1_send_byte(uint8_t ch)
{
    while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
    USART_SendData(USART1, ch);
    while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET);
}

void uart1_send_buf(const uint8_t *buf, uint16_t len)
{
    uint16_t i;
    for (i = 0; i < len; i++)
        uart1_send_byte(buf[i]);
}

/* printf 重定向 → USART1（需勾选 Use MicroLIB） */
int fputc(int ch, FILE *f)
{
    (void)f;
    uart1_send_byte((uint8_t)ch);
    return ch;
}
