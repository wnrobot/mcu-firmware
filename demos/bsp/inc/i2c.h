#ifndef __I2C_H__
#define __I2C_H__

#include "stm32f10x.h"

/* study 学习版“软件模拟 I²C”（GPIO 位翻转）—— 按开发板现状选用现有 GPIO：
 *    SCL = PB6，SDA = PB7（板上 MPU6050 所在的 I²C1 网络，已带 10K 外部上拉）
 * 为什么用软件模拟：
 *   ① 只用“板上现有可用 GPIO”，不依赖 I²C 外设/复用配置；
 *   ② 规避 F1 硬件 I²C 的总线锁死等 errata，逻辑透明、示波器/逻辑分析仪上波形直观。
 * 电气与时序：
 *   开漏输出(Out_OD) + 板上 10K 上拉；释放=写 1，拉低=写 0；读引脚用 IDR；
 *   半周期约 5us → 约 100kHz（10K 上拉下比 400kHz 更稳）。 */

#define I2C_SCL_PORT   GPIOB
#define I2C_SCL_PIN    GPIO_Pin_6
#define I2C_SDA_PORT   GPIOB
#define I2C_SDA_PIN    GPIO_Pin_7

void    i2c_init(void);
void    i2c_start(void);
void    i2c_stop(void);
uint8_t i2c_write_byte(uint8_t b);              /* 返回 0=收到 ACK, 1=NACK */
uint8_t i2c_read_byte(uint8_t ack);             /* ack=1 主机发 ACK，0 发 NACK */

uint8_t i2c_probe(uint8_t dev7);                /* 返回 0=器件在线(有 ACK) */
uint8_t i2c_write_reg(uint8_t dev7, uint8_t reg, uint8_t val);
uint8_t i2c_read_regs(uint8_t dev7, uint8_t reg, uint8_t *buf, uint8_t len);

#endif /* __I2C_H__ */
