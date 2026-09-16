/**
 * @file bsp_display_driver.c
 * @author 未农 (wn)
 * @brief 
 * @version 0.1
 * @date 2025-04-25
 * 
 * @copyright Copyright (c) 2025
 * 
 */

/********************************** Includes *********************************/
#include "bsp_display_driver.h"
#include "uart.h"


/********************************** Defines **********************************/


/********************************** Variables ********************************/
static UART4_REC_BUF uart4_rec_buf;

/********************************** Functions ********************************/

UART4_REC_BUF* display_getData_p(void)
{
    return &uart4_rec_buf;
}


void UART4_IRQHandler(void)		
{
	uint8_t received_byte;
  
	if(USART_GetITStatus(UART4, USART_IT_RXNE) == SET) 
	{
		if(uart4_rec_buf.rec_idle_flag == 0)
		{
			received_byte = USART_ReceiveData(UART4);
			uart4_rec_buf.rec_buf[uart4_rec_buf.rec_index++] = received_byte;			
			if(uart4_rec_buf.rec_index >= 255) uart4_rec_buf.rec_index = 0;
		}

		USART_ClearITPendingBit(UART4, USART_IT_RXNE);	
	}  

	if(USART_GetITStatus(UART4, USART_IT_IDLE) == SET) 
	{  
		UART4->SR;
		UART4->DR;
		uart4_rec_buf.rec_idle_flag = 1;
	}
}
