#ifndef __CAN_H__
#define __CAN_H__

#include "stm32f10x.h"

/* study 学习版 CAN1（按开发板原理图适配）：
 *  - 位时序：APB1=36MHz / Prescaler=4 / (1 + BS1(6tq) + BS2(2tq)) = 1 Mbps；
 *  - 过滤器：32 位掩码、全通 → FIFO0；
 *  - 中断：**只使能 FIFO0 收帧中断(FMP0)**。
 *    ★ 发送采用“轮询等待 + 超时”，不使能发送邮箱空中断(TME)。
 *      若要使能 TME，必须在 app 中实现 USB_HP_CAN1_TX_IRQHandler；
 *      否则发送成功后中断会落到 startup 的 weak 默认处理（死循环），
 *      现象是“串口只有横幅、之后没有任何输出”。
 *  - 提供 Normal / Silent_LoopBack 两种模式供 03_can 演示切换。 */

void CAN1_GPIO_Init(void);              /* PA11=RX 上拉输入, PA12=TX 复用推挽 */
void CAN1_Init(uint8_t loopback);       /* loopback=1 静默回环自测，0 正常模式 */
uint8_t CAN1_TxTestFrame(void);         /* 发一帧标准帧 0x123(8B)；1=发送成功, 0=失败/超时 */

#endif /* __CAN_H__ */
