/**
 * @file i2c.c  (study 学习版，软件模拟 I²C)
 * @brief PB6=SCL / PB7=SDA 位翻转实现 I²C 主机（开漏 + 板上 10K 上拉）。
 */
#include "i2c.h"
#include "delay.h"          /* delay_us() */

#define SCL_H()   GPIO_SetBits(I2C_SCL_PORT, I2C_SCL_PIN)
#define SCL_L()   GPIO_ResetBits(I2C_SCL_PORT, I2C_SCL_PIN)
#define SDA_H()   GPIO_SetBits(I2C_SDA_PORT, I2C_SDA_PIN)
#define SDA_L()   GPIO_ResetBits(I2C_SDA_PORT, I2C_SDA_PIN)
#define SDA_READ() GPIO_ReadInputDataBit(I2C_SDA_PORT, I2C_SDA_PIN)

static void i2c_delay(void) { delay_us(5); }   /* 半周期 ≈5us → 约 100kHz */

void i2c_init(void)
{
    GPIO_InitTypeDef gi = {0};

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    gi.GPIO_Pin   = I2C_SCL_PIN | I2C_SDA_PIN;
    gi.GPIO_Mode  = GPIO_Mode_Out_OD;      /* 开漏；高电平靠板上 10K 上拉 */
    gi.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &gi);

    SCL_H();
    SDA_H();
}

void i2c_start(void)
{
    SDA_H(); SCL_H(); i2c_delay();
    SDA_L(); i2c_delay();                  /* SCL 高时 SDA 下降沿 = START */
    SCL_L(); i2c_delay();
}

void i2c_stop(void)
{
    SDA_L(); SCL_H(); i2c_delay();
    SDA_H(); i2c_delay();                  /* SCL 高时 SDA 上升沿 = STOP */
}

uint8_t i2c_write_byte(uint8_t b)
{
    uint8_t i, ack;

    for (i = 0; i < 8u; i++)
    {
        if (b & 0x80u) SDA_H(); else SDA_L();
        b <<= 1;
        i2c_delay();
        SCL_H(); i2c_delay();
        SCL_L(); i2c_delay();
    }

    SDA_H();                               /* 释放 SDA，读从机 ACK */
    i2c_delay();
    SCL_H(); i2c_delay();
    ack = SDA_READ() ? 1u : 0u;            /* 0 = ACK */
    SCL_L(); i2c_delay();

    return ack;
}

uint8_t i2c_read_byte(uint8_t ack)
{
    uint8_t i, b = 0;

    SDA_H();
    for (i = 0; i < 8u; i++)
    {
        b <<= 1;
        i2c_delay();
        SCL_H(); i2c_delay();
        if (SDA_READ()) b |= 0x01u;
        SCL_L(); i2c_delay();
    }

    if (ack) SDA_L(); else SDA_H();        /* 主机应答：最后一个字节回 NACK */
    i2c_delay();
    SCL_H(); i2c_delay();
    SCL_L(); i2c_delay();
    SDA_H();

    return b;
}

uint8_t i2c_probe(uint8_t dev7)
{
    uint8_t ack;

    i2c_start();
    ack = i2c_write_byte((uint8_t)(dev7 << 1));   /* 写方向地址 */
    i2c_stop();

    return ack;                            /* 0 = 有 ACK，器件在线 */
}

uint8_t i2c_write_reg(uint8_t dev7, uint8_t reg, uint8_t val)
{
    i2c_start();
    if (i2c_write_byte((uint8_t)(dev7 << 1))) { i2c_stop(); return 1u; }
    if (i2c_write_byte(reg))                  { i2c_stop(); return 1u; }
    if (i2c_write_byte(val))                  { i2c_stop(); return 1u; }
    i2c_stop();

    return 0u;
}

uint8_t i2c_read_regs(uint8_t dev7, uint8_t reg, uint8_t *buf, uint8_t len)
{
    uint8_t i;

    i2c_start();
    if (i2c_write_byte((uint8_t)(dev7 << 1)))       { i2c_stop(); return 1u; }  /* 写地址 */
    if (i2c_write_byte(reg))                        { i2c_stop(); return 1u; }  /* 寄存器号 */

    i2c_start();                                                                 /* repeated START */
    if (i2c_write_byte((uint8_t)((dev7 << 1) | 1u))){ i2c_stop(); return 1u; }  /* 读地址 */

    for (i = 0; i < len; i++)
        buf[i] = i2c_read_byte((i + 1u < len) ? 1u : 0u);

    i2c_stop();

    return 0u;
}
