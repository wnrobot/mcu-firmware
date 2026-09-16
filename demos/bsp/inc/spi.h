#ifndef __SPI_H__
#define __SPI_H__

#include "stm32f10x.h"

/* study 学习版 SPI2 主机（按开发板现状）：
 *   SCK=PB13、MISO=PB14、MOSI=PB15（SPI2 默认映射，无需 remap）；
 *   CS=PB12 用普通 GPIO 软件控制（空闲高）—— 不用硬件 NSS，时序可控、可扩展多从机。
 *   SPI2 挂 APB1(36MHz)：预分频 8 → 4.5MHz（保守安全，W25Q64 支持更高）。
 *   模式：Mode 0（CPOL=0 / CPHA=1Edge）、8bit、MSB first、全双工；
 *   纯轮询收发，不使用中断/DMA（避免未实现中断处理函数带来的隐患）。 */

#define SPI_CS_PORT    GPIOB
#define SPI_CS_PIN     GPIO_Pin_12
#define SPI_CS_LOW()   GPIO_ResetBits(SPI_CS_PORT, SPI_CS_PIN)
#define SPI_CS_HIGH()  GPIO_SetBits(SPI_CS_PORT, SPI_CS_PIN)

void    spi2_init(void);
uint8_t spi2_rw(uint8_t tx);       /* 全双工：发送 1 字节并返回同时收到的 1 字节 */

#endif /* __SPI_H__ */
