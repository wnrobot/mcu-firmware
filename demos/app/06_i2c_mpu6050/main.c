/**
 * @file 06_i2c_mpu6050/main.c —— 软件模拟 I²C 读取板载 MPU6050
 * @brief 板载 MPU6050 接在 PB6(SCL)/PB7(SDA)（10K 上拉）。本示例用 GPIO 位翻转实现 I²C：
 *          ① 探测器件地址（0x68 或 0x69，取决于板上 AD0 接法）
 *          ② 读 WHO_AM_I(0x75)，正常应为 0x68
 *          ③ 唤醒（PWR_MGMT_1(0x6B) 写 0x00 清 SLEEP）后周期读取 加速度/温度/角速度
 * 现象：串口打印 地址/WHO_AM_I 与三轴数据；读到数据后继电器 K3 吸合。
 * 接线：无需外接；板上 P11 排针即 PB6/PB7，可挂逻辑分析仪看 I²C 波形。
 * 学习点：起始/停止/字节收发/ACK 时序、重复起始读寄存器、开漏+上拉。
 */
#include <stdio.h>

#include "delay.h"
#include "gpio.h"
#include "uart.h"
#include "i2c.h"

#define MPU_ADDR_A    0x68u
#define MPU_ADDR_B    0x69u

#define REG_WHO_AM_I      0x75u
#define REG_PWR_MGMT_1    0x6Bu
#define REG_ACCEL_XOUT_H  0x3Bu    /* 0x3B..0x40: AX AY AZ；0x41..0x42: TEMP；0x43..0x48: GX GY GZ */
#define ACCEL_SCALE       16384.0f /* ±2g  → 16384 LSB/g  */
#define GYRO_SCALE        131.0f   /* ±250dps → 131 LSB/(°/s) */

void SysTick_Handler(void) { }

static int16_t be16(const uint8_t *p)
{
    return (int16_t)(((uint16_t)p[0] << 8) | (uint16_t)p[1]);
}

int main(void)
{
    uint8_t who = 0u, buf[14];
    uint8_t addr = 0u;

    delay_init();
    gpio_init();
    uart1_init();
    i2c_init();

    printf("\r\n[06_i2c] soft-I2C on PB6(SCL)/PB7(SDA), 100kHz\r\n");

    /* ① 探测地址 */
    if (i2c_probe(MPU_ADDR_A) == 0u)      addr = MPU_ADDR_A;
    else if (i2c_probe(MPU_ADDR_B) == 0u) addr = MPU_ADDR_B;

    if (addr == 0u)
    {
        printf("[06_i2c] MPU6050 not found (0x68/0x69 both NACK).\r\n");
        printf("         check PB6/PB7 wiring, 10K pull-up, and that P11 header is not shorted.\r\n");
        while (1) { delay_ms(1000); }
    }

    /* ② WHO_AM_I */
    if (i2c_read_regs(addr, REG_WHO_AM_I, &who, 1u) == 0u)
        printf("[06_i2c] found addr=0x%02X  WHO_AM_I=0x%02X (expect 0x68)\r\n", addr, who);
    else
        printf("[06_i2c] read WHO_AM_I failed\r\n");

    /* ③ 唤醒 */
    (void)i2c_write_reg(addr, REG_PWR_MGMT_1, 0x00u);
    delay_ms(50);

    while (1)
    {
        if (i2c_read_regs(addr, REG_ACCEL_XOUT_H, buf, 14u) == 0u)
        {
            int16_t ax = be16(&buf[0]), ay = be16(&buf[2]), az = be16(&buf[4]);
            int16_t tp = be16(&buf[6]);
            int16_t gx = be16(&buf[8]), gy = be16(&buf[10]), gz = be16(&buf[12]);

            printf("[06_i2c] acc(g)=%d.%03d %d.%03d %d.%03d  temp=%d.%02d C  gyro(dps)=%d %d %d\r\n",
                   (int)(ax / ACCEL_SCALE), (int)((ax < 0 ? -ax : ax) % 16384) * 1000 / 16384,
                   (int)(ay / ACCEL_SCALE), (int)((ay < 0 ? -ay : ay) % 16384) * 1000 / 16384,
                   (int)(az / ACCEL_SCALE), (int)((az < 0 ? -az : az) % 16384) * 1000 / 16384,
                   (int)(tp / 340), (int)((tp < 0 ? -tp : tp) % 340) * 100 / 340,
                   (int)(gx / GYRO_SCALE), (int)(gy / GYRO_SCALE), (int)(gz / GYRO_SCALE));

            OUT_ON();                     /* 读到数据 → 继电器指示 */
        }
        else
        {
            printf("[06_i2c] read accel/temp/gyro failed\r\n");
            OUT_OFF();
        }

        delay_ms(500);
    }
}
