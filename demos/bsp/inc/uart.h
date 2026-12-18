#ifndef __UART_H__
#define __UART_H__

#include "stm32f10x.h"

/* study 学习版 USART1：115200 8N1。
 * 00_blank / 01_gpio：轮询发送 + printf 重定向；
 * 02_uart 阶段：本文件追加 RXNE/IDLE/DMA 接收支持（后续课程）。 */

void uart1_init(void);               /* USART1 115200 8N1，轮询收发 */
void uart1_send_byte(uint8_t ch);    /* 轮询发送 1 字节 */
void uart1_send_buf(const uint8_t *buf, uint16_t len);

#endif /* __UART_H__ */
