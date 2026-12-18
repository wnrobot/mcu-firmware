/**
 * @file can.c  (study 学习版，按开发板原理图适配)
 * @brief CAN1：1Mbps，Normal / Silent_LoopBack 可切换。
 *        bxCAN 要点：GPIO → 位时序 → 过滤器 → 中断(RX FIFO0)。
 *        发送用“轮询等待 + 超时”，**不使能 TME 发送中断**（详见 CAN1_Init 注释）。
 */
#include "can.h"

void CAN1_GPIO_Init(void)
{
    GPIO_InitTypeDef gi = {0};

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    gi.GPIO_Pin   = GPIO_Pin_12;               /* CAN_TX */
    gi.GPIO_Speed = GPIO_Speed_50MHz;
    gi.GPIO_Mode  = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOA, &gi);

    gi.GPIO_Pin   = GPIO_Pin_11;               /* CAN_RX 上拉输入 */
    gi.GPIO_Mode  = GPIO_Mode_IPU;
    GPIO_Init(GPIOA, &gi);
}

void CAN1_Init(uint8_t loopback)
{
    CAN_InitTypeDef can;
    CAN_FilterInitTypeDef flt;
    NVIC_InitTypeDef nvic;

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_CAN1, ENABLE);
    CAN_DeInit(CAN1);
    CAN_StructInit(&can);

    can.CAN_TTCM = DISABLE;
    can.CAN_ABOM = ENABLE;                    /* 总线关闭自动恢复 */
    can.CAN_AWUM = ENABLE;
    can.CAN_NART = DISABLE;                   /* 自动重发使能 */
    can.CAN_RFLM = DISABLE;
    can.CAN_TXFP = DISABLE;
    can.CAN_Mode = loopback ? CAN_Mode_Silent_LoopBack : CAN_Mode_Normal;

    /* APB1=36MHz → 36M / 4 / (1+6+2) = 1Mbps */
    can.CAN_SJW = CAN_SJW_1tq;
    can.CAN_BS1 = CAN_BS1_6tq;
    can.CAN_BS2 = CAN_BS2_2tq;
    can.CAN_Prescaler = 4;
    CAN_Init(CAN1, &can);

    /* 过滤器 0：32 位掩码、全通 → FIFO0 */
    flt.CAN_FilterActivation = ENABLE;
    flt.CAN_FilterFIFOAssignment = CAN_FIFO0;
    flt.CAN_FilterMode = CAN_FilterMode_IdMask;
    flt.CAN_FilterNumber = 0;
    flt.CAN_FilterScale = CAN_FilterScale_32bit;
    flt.CAN_FilterIdHigh = 0x0000;
    flt.CAN_FilterIdLow = 0x0000;
    flt.CAN_FilterMaskIdHigh = 0x0000;
    flt.CAN_FilterMaskIdLow = 0x0000;
    CAN_FilterInit(&flt);

    /* 中断：只使能 FIFO0 收帧中断(FMP0)
     * ★ 不使能 TME：本示例发送用“轮询 + 超时”，不需要发送中断。
     *   若要使能 TME，必须在 app 中实现 USB_HP_CAN1_TX_IRQHandler 清标志，
     *   否则会落到 startup 的 weak 默认处理(死循环) → 程序卡死。 */
    CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE);

    nvic.NVIC_IRQChannel = USB_LP_CAN1_RX0_IRQn;
    nvic.NVIC_IRQChannelPreemptionPriority = 2;
    nvic.NVIC_IRQChannelSubPriority = 0;
    nvic.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&nvic);

    /* 不使能 USB_HP_CAN1_TX_IRQn（本示例不使用发送中断） */
}

uint8_t CAN1_TxTestFrame(void)
{
    CanTxMsg tx = {0};
    uint8_t  i, mbox;
    uint32_t guard = 200000u;                 /* 超时保护：总线上无 ACK 时不死等 */

    tx.StdId = 0x123;
    tx.IDE   = CAN_Id_Standard;
    tx.RTR   = CAN_RTR_Data;
    tx.DLC   = 8;
    for (i = 0; i < 8; i++)
        tx.Data[i] = 0x10 + i;               /* 递增测试数据 */

    mbox = CAN_Transmit(CAN1, &tx);
    if (mbox == CAN_TxStatus_NoMailBox)      /* 3 个发送邮箱都被占用 */
        return 0u;

    /* 轮询等待发送完成（带超时） */
    while (CAN_TransmitStatus(CAN1, mbox) == CAN_TxStatus_Pending)
    {
        if (--guard == 0u)
            return 0u;                       /* 超时：多为 Normal 模式无第二节点给出 ACK */
    }

    return (CAN_TransmitStatus(CAN1, mbox) == CAN_TxStatus_Ok) ? 1u : 0u;
}
