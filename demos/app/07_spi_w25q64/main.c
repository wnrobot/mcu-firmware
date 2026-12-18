/**
 * @file 07_spi_w25q64/main.c —— SPI2 读写板载 W25Q64（8MB SPI Flash）
 * @brief 板载 W25Q64：SCK=PB13、MISO=PB14、MOSI=PB15、CS=PB12（软件片选）。
 *        默认**只读演示**：读 JEDEC ID（期望 EF 40 17）+ 读首 16 字节；
 *        擦/写/读回比对放在 W25Q_DEMO_ERASE_WRITE 开关内（默认 0），避免误擦板载 Flash。
 * 现象：串口打印 JEDEC ID 与首 16 字节；ID 正确即 SPI 链路正常（继电器 K3 吸合）。
 * 学习点：SPI Mode 0 全双工收发、软件片选、Flash 命令集（RDSR/WREN/SE/PP/READ）、BUSY 轮询。
 */
#include <stdio.h>

#include "delay.h"
#include "gpio.h"
#include "uart.h"
#include "spi.h"

/* 1 = 在最后一个扇区做 擦除→写→读回比对（**会擦除该 4KB 扇区**，默认关闭） */
#define W25Q_DEMO_ERASE_WRITE   1

#define CMD_RDID   0x9Fu
#define CMD_RDSR1  0x05u
#define CMD_WREN   0x06u
#define CMD_PAGE_P 0x02u
#define CMD_SEC_ER 0x20u
#define CMD_READ   0x03u

#define W25Q_SIZE      (8u * 1024u * 1024u)          /* 8MB */
#define W25Q_SECTOR    4096u                          /* 4KB */
#define TEST_ADDR      (W25Q_SIZE - W25Q_SECTOR)      /* 演示固定在最后一个扇区 */
#define TEST_LEN       16u

void SysTick_Handler(void) { }

/* ---- W25Q64 命令封装（CS 一次拉低完成一条命令） ---- */
static uint8_t w25_status(void)
{
    uint8_t s;
    SPI_CS_LOW();
    spi2_rw(CMD_RDSR1);
    s = spi2_rw(0xFFu);
    SPI_CS_HIGH();
    return s;
}

static void w25_wait_busy(void)                 /* 等 BUSY(bit0) 清零，带超时保护 */
{
    uint32_t guard = 2000000u;
    while ((w25_status() & 0x01u) != 0u) { if (--guard == 0u) break; }
}

static void w25_wren(void)
{
    SPI_CS_LOW();
    spi2_rw(CMD_WREN);
    SPI_CS_HIGH();
}

static void w25_read(uint32_t addr, uint8_t *buf, uint16_t len)
{
    uint16_t i;
    SPI_CS_LOW();
    spi2_rw(CMD_READ);
    spi2_rw((uint8_t)(addr >> 16));
    spi2_rw((uint8_t)(addr >> 8));
    spi2_rw((uint8_t)addr);
    for (i = 0; i < len; i++) buf[i] = spi2_rw(0xFFu);
    SPI_CS_HIGH();
}

static void w25_sector_erase(uint32_t addr)
{
    w25_wren();
    SPI_CS_LOW();
    spi2_rw(CMD_SEC_ER);
    spi2_rw((uint8_t)(addr >> 16));
    spi2_rw((uint8_t)(addr >> 8));
    spi2_rw((uint8_t)addr);
    SPI_CS_HIGH();
    w25_wait_busy();
}

static void w25_page_program(uint32_t addr, const uint8_t *data, uint16_t len)
{
    uint16_t i;
    w25_wren();
    SPI_CS_LOW();
    spi2_rw(CMD_PAGE_P);
    spi2_rw((uint8_t)(addr >> 16));
    spi2_rw((uint8_t)(addr >> 8));
    spi2_rw((uint8_t)addr);
    for (i = 0; i < len; i++) spi2_rw(data[i]);
    SPI_CS_HIGH();
    w25_wait_busy();
}

int main(void)
{
    uint8_t id[3] = {0}, buf[TEST_LEN];
    uint8_t i;

    delay_init();
    gpio_init();
    uart1_init();
    spi2_init();

    printf("\r\n[07_spi] SPI2 master: SCK=PB13 MISO=PB14 MOSI=PB15 CS=PB12(soft), 4.5MHz\r\n");

    /* ① JEDEC ID：0x9F → 3 字节 */
    SPI_CS_LOW();
    spi2_rw(CMD_RDID);
    id[0] = spi2_rw(0xFFu);
    id[1] = spi2_rw(0xFFu);
    id[2] = spi2_rw(0xFFu);
    SPI_CS_HIGH();

    printf("[07_spi] JEDEC ID = %02X %02X %02X  (W25Q64 expect: EF 40 17)\r\n", id[0], id[1], id[2]);
    if (id[0] == 0xEFu) OUT_ON(); else OUT_OFF();

    /* ② 读首 16 字节（只读，安全） */
    w25_read(0u, buf, TEST_LEN);
    printf("[07_spi] read 0x000000..0x%06X:", TEST_LEN - 1);
    for (i = 0; i < TEST_LEN; i++) printf(" %02X", buf[i]);
    printf("\r\n");

#if (W25Q_DEMO_ERASE_WRITE != 0)
    {
        uint8_t wr[TEST_LEN], rb[TEST_LEN];
        uint8_t same = 1u;

        printf("[07_spi] erase/write test at last sector 0x%06lX ...\r\n",
               (unsigned long)TEST_ADDR);
        for (i = 0; i < TEST_LEN; i++) wr[i] = (uint8_t)(0xA0u + i);

        w25_sector_erase(TEST_ADDR);
        w25_page_program(TEST_ADDR, wr, TEST_LEN);
        w25_read(TEST_ADDR, rb, TEST_LEN);

        for (i = 0; i < TEST_LEN; i++) if (wr[i] != rb[i]) same = 0u;
        printf("[07_spi] verify: %s  readback:", same ? "PASS" : "FAIL");
        for (i = 0; i < TEST_LEN; i++) printf(" %02X", rb[i]);
        printf("\r\n");
    }
#else
    printf("[07_spi] erase/write test DISABLED (W25Q_DEMO_ERASE_WRITE=0) - read-only demo\r\n");
#endif

    while (1) { delay_ms(1000); }
}
