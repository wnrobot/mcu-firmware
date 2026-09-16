/**
 * @file spi.c  (study 学习版)
 * @brief SPI2 主机：SCK=PB13 / MISO=PB14 / MOSI=PB15，PB12 软件片选（空闲高）。
 */
#include "spi.h"

void spi2_init(void)
{
    GPIO_InitTypeDef gi = {0};
    SPI_InitTypeDef  si = {0};

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_SPI2, ENABLE);

    /* PB13=SCK, PB14=MISO, PB15=MOSI：复用推挽 */
    gi.GPIO_Pin   = GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15;
    gi.GPIO_Mode  = GPIO_Mode_AF_PP;
    gi.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &gi);

    /* PB12=CS：普通推挽输出，空闲高 */
    gi.GPIO_Pin  = SPI_CS_PIN;
    gi.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_Init(SPI_CS_PORT, &gi);
    SPI_CS_HIGH();

    /* 主机、全双工、8bit、Mode 0、软件 NSS、4.5MHz */
    si.SPI_Direction         = SPI_Direction_2Lines_FullDuplex;   /* 注意：不是 1Line_Tx */
    si.SPI_Mode              = SPI_Mode_Master;
    si.SPI_DataSize          = SPI_DataSize_8b;
    si.SPI_CPOL              = SPI_CPOL_Low;
    si.SPI_CPHA              = SPI_CPHA_1Edge;
    si.SPI_NSS               = SPI_NSS_Soft;
    si.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_8;
    si.SPI_FirstBit          = SPI_FirstBit_MSB;
    si.SPI_CRCPolynomial     = 7;
    SPI_Init(SPI2, &si);

    SPI_Cmd(SPI2, ENABLE);
}

uint8_t spi2_rw(uint8_t tx)
{
    while (SPI_I2S_GetFlagStatus(SPI2, SPI_I2S_FLAG_TXE) == RESET);
    SPI_I2S_SendData(SPI2, tx);
    while (SPI_I2S_GetFlagStatus(SPI2, SPI_I2S_FLAG_RXNE) == RESET);

    return (uint8_t)SPI_I2S_ReceiveData(SPI2);
}
