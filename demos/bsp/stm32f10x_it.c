/**
 * @file stm32f10x_it.c  (study 学习版)
 * @brief 学习工程异常/中断处理。
 *        - 内核异常：空处理（死循环便于调试定位）；
 *        - 业务外设中断：按课程进度在本文件追加（02_uart 的 RXNE 等）；
 *        - SVC/PendSV/SysTick：不在此定义；startup 提供 weak 默认。
 *          FreeRTOS 课程(05)中由 app 覆盖定义以接入 FreeRTOS 内核。
 */
#include "stm32f10x.h"

void NMI_Handler(void)          { }
void HardFault_Handler(void)    { while (1); }
void MemManage_Handler(void)    { while (1); }
void BusFault_Handler(void)     { while (1); }
void UsageFault_Handler(void)   { while (1); }
void DebugMon_Handler(void)     { }
