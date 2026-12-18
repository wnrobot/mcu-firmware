/**
  ******************************************************************************
  * @file    GPIO/IOToggle/stm32f10x_it.c 
  * @author  MCD Application Team
  * @version V3.5.0
  * @date    08-April-2011
  * @brief   Main Interrupt Service Routines.
  *          This file provides template for all exceptions handler and peripherals
  *          interrupt service routine.
  ******************************************************************************
  * @attention
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x_it.h" 
#include "can_queue.h"
#include "bsp_motor_handler.h"
#include "bsp_ibus_driver.h"
#include "bsp_uart_driver.h"
#include "bsp_ultrasonic_driver.h"


uint8_t ultrasonic_rxbuff[ULTRASONIC_RXBUFFER_SIZE];
uint8_t ultrasonic_rx_index, ultrasonic_rec_over;

void NMI_Handler(void)
{
}
 

void HardFault_Handler(void)
{
  /* Go to infinite loop when Hard Fault exception occurs */
  while (1)
  {
		
  }
}
 
void MemManage_Handler(void)
{
  /* Go to infinite loop when Memory Manage exception occurs */
  while (1)
  {
  }
}

 
void BusFault_Handler(void)
{
  /* Go to infinite loop when Bus Fault exception occurs */
  while (1)
  {
  }
}
 
void UsageFault_Handler(void)
{
  /* Go to infinite loop when Usage Fault exception occurs */
  while (1)
  {
  }
}
 
//void SVC_Handler(void)
//{
//}
 
void DebugMon_Handler(void)
{
}
 
//void PendSV_Handler(void)
//{
//}
 
//void SysTick_Handler(void)
//{
//		timer_prd_irq();
//}

/******************************************************************************/
/*                 STM32F10x Peripherals Interrupt Handlers                   */
/*  Add here the Interrupt Handler for the used peripheral(s) (PPP), for the  */
/*  available peripheral interrupt handler's name please refer to the startup */
/*  file (startup_stm32f10x_xx.s).                                            */
/******************************************************************************/

void USART1_IRQHandler(void)
{
	if(USART_GetITStatus(USART1, USART_IT_IDLE) != RESET)
	{
		/* read the data to clear receive idle interrupt flag */
		uart_dmarx_idle_isr(DEV_UART1);
		USART_ReceiveData(USART1);
	}
}

void DMA1_Channel4_IRQHandler(void)
{
	if(DMA_GetITStatus(DMA1_IT_TC4))
	{
		uart_dmatx_done_isr(DEV_UART1);
		DMA_ClearFlag(DMA1_FLAG_TC4);
        DMA_Cmd(DMA1_Channel4, DISABLE);
	}
}

void DMA1_Channel5_IRQHandler(void)
{
	if(DMA_GetITStatus(DMA1_IT_TC5))
	{
		uart_dmarx_done_isr(DEV_UART1);
		DMA_ClearFlag(DMA1_FLAG_TC5);
	}
	if(DMA_GetITStatus(DMA1_IT_HT5))
	{
		uart_dmarx_half_done_isr(DEV_UART1);
		DMA_ClearFlag(DMA1_FLAG_HT5);
	}
}

void UART5_IRQHandler(void)		//ibus
{
	uint8_t rec;
	if(USART_GetITStatus( UART5, USART_IT_RXNE )!= RESET) 
	{
		rec = UART5->DR;
		ibus_driver_input_byte(rec);
	}		
}

/********************************************/
void USB_LP_CAN1_RX0_IRQHandler(void)  //CAN接收中断
{
	CanRxMsg RxMessage;

	if(CAN_GetITStatus(CAN1,CAN_IT_FMP0 )!=RESET)
	{
		CAN_GetITStatus (CAN1,CAN_IT_FMP0);
		CAN_Receive(CAN1, CAN_FIFO0, &RxMessage);		//接收函数

		ican_rec_analyse( &RxMessage );	//分析函数
	}
}

//can发送中断
void USB_HP_CAN1_TX_IRQHandler(void)
{
	if (CAN_GetITStatus(CAN1, CAN_IT_TME) != RESET)
	{
		CAN_ClearITPendingBit(CAN1, CAN_IT_TME); 
		can_queue_send_irq(get_canbus_queue_p());   //发送函数    
	}
}

void USART2_IRQHandler(void)
{
	
	uint8_t temp;
	
	if(USART_GetFlagStatus(USART2, USART_FLAG_ORE) != RESET)
	{
		USART_ReceiveData(USART2);
		//USART_ClearFlag();
	}
	
	if(USART_GetITStatus(USART2, USART_IT_RXNE) != RESET)
	{
		temp = USART_ReceiveData(USART2);
		
		if(ultrasonic_rx_index > ULTRASONIC_RXBUFFER_SIZE)
		{
			return;
		}
		
		ultrasonic_rxbuff[ultrasonic_rx_index++] = temp;
	}
	
	else if(USART_GetFlagStatus(USART2, USART_FLAG_IDLE) != RESET)
	{
		USART_ReceiveData(USART2);
		ultrasonic_rec_over = 1;
		ultrasonic_rx_index = 0;
		ultrasonic_rec();
		//USART_ClearITPendingBit();
	}
	
}


