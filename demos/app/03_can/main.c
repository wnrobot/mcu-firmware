/**
 * @file 03_can/main.c —— CAN 总线（自测回环 + 外部抓包）
 * @brief 默认 CAN_Mode_Silent_LoopBack：自己发 0x123 自己收，验证
 *        CAN1 外设/位时序/过滤器/中断全链路（无需任何外部 CAN 设备）。
 *        现象：每 100ms 发一帧；每 500ms 打印发送/接收统计；收到测试帧后继电器 K3 吸合。
 *
 * ★ 学习点（也是一个常见“坑”）：本示例发送用“轮询等待 + 超时”，**不使能发送中断 TME**。
 *   若使能了 TME 却没有实现 USB_HP_CAN1_TX_IRQHandler，发送成功触发中断后会落到
 *   startup 的 weak 默认处理（死循环），表现就是“只打印了横幅、后面没有任何输出”。
 *   下面仍提供了该中断处理函数作为防御与示范。
 *
 * 进阶（用板上真实 CAN 总线，板载收发器 U7 SN65VHD230）：
 *   1) 把下面 CAN_DEMO_LOOPBACK 改为 0（CAN_Mode_Normal）；
 *   2) CANH/CANL 从板上 P7(Header4) 或 P4(RJ45) 引出；PA12→TXD、PA11→RXD；
 *      ★ 总线两端各需一个 120Ω：板上 R14(120R) 是否接入由 J2 跳线决定；
 *   3) 分析仪设 1Mbps 观察 0x123 帧。
 *      注意：Normal 模式若总线上没有其它节点给出 ACK，发送会失败（打印里 fail 计数增长），
 *      需要接分析仪 / 第二块板 / 整机电机总线。
 */
#include <stdio.h>

#include "delay.h"
#include "gpio.h"
#include "uart.h"
#include "can.h"

#define CAN_DEMO_LOOPBACK   1     /* 1=静默回环自测；0=Normal 外部总线 */

volatile uint32_t g_rx_cnt = 0;   /* 收到的帧数 */
volatile uint32_t g_rx_ok   = 0;  /* 收到的 0x123 测试帧数 */

void SysTick_Handler(void) { }

/* CAN 接收中断：FIFO0 有报文 */
void USB_LP_CAN1_RX0_IRQHandler(void)
{
    CanRxMsg rx;

    if (CAN_GetITStatus(CAN1, CAN_IT_FMP0) != RESET)
    {
        CAN_Receive(CAN1, CAN_FIFO0, &rx);        /* CAN_Receive 内部会释放邮箱；FMP0 随 FIFO 空自动清零 */
        g_rx_cnt++;
        if (rx.StdId == 0x123 && rx.DLC == 8)
            g_rx_ok++;
    }
}

/* CAN 发送中断（本示例未使能 TME，仅作“防御 + 示范”）：
 * 一旦有人把 TME 使能，有它就不会再落到 startup 的 weak 默认死循环里。 */
void USB_HP_CAN1_TX_IRQHandler(void)
{
    if (CAN_GetITStatus(CAN1, CAN_IT_TME) != RESET)
        CAN_ClearITPendingBit(CAN1, CAN_IT_TME);
}

int main(void)
{
    uint32_t loop = 0, tx_ok = 0, tx_fail = 0;

    delay_init();
    gpio_init();
    uart1_init();

    CAN1_GPIO_Init();
    CAN1_Init(CAN_DEMO_LOOPBACK);

    printf("\r\n[03_can] CAN1 @1Mbps, mode=%s\r\n",
           CAN_DEMO_LOOPBACK ? "Silent_LoopBack" : "Normal");
    printf("         tx=0x123 every 100ms, print every 500ms\r\n");

    while (1)
    {
        if (CAN1_TxTestFrame()) tx_ok++; else tx_fail++;   /* 发一帧 0x123 */

        if ((loop % 5) == 0)                      /* 每 ~500ms 打印一次 */
        {
            printf("[03_can] tx=0x123 ok=%lu fail=%lu | rx_total=%lu rx_ok=%lu\r\n",
                   (unsigned long)tx_ok, (unsigned long)tx_fail,
                   (unsigned long)g_rx_cnt, (unsigned long)g_rx_ok);
            if (g_rx_ok) OUT_ON(); else OUT_OFF();   /* 收到测试帧即吸合继电器 K3 指示 */
        }
        loop++;
        delay_ms(100);
    }
}
