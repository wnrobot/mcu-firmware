/**
 * @file bsp_battery_driver.c
 * @author 未农 (wn)
 * @brief 
 * @version 0.1
 * @date 2025-04-24
 * 
 * @copyright Copyright (c) 2025
 * 
 */

/********************************** Includes *********************************/
#include "bsp_battery_driver.h"


#include "FreeRTOS.h"
#include "task.h"

/********************************** Defines **********************************/


/********************************** Variables ********************************/
static ModbusRecData rec_data = {0};


/********************************** Functions ********************************/
ModbusRecData* ModbusDriver_GetRecData(void)
{
    return &rec_data;  // 返回静态全局变量rec_data的指针
}

/**
 * @brief 
 * 
 * @param current_time 
 */
void ModbusDriver_UpdateTimestamp(uint32_t current_time)
{
    rec_data.last_recv_time = current_time;
    rec_data.comm_status = 0; // 收到数据时重置通信状态为正常
}

/**
 * @brief 
 * 
 * @return uint8_t 
 */
uint8_t ModbusDriver_CheckCommStatus(void)
{
    uint32_t current_time = xTaskGetTickCount();
    
    // 检查是否超时
    if((current_time - rec_data.last_recv_time) > pdMS_TO_TICKS(MODBUS_TIMEOUT_MS))
    {
        rec_data.comm_status = 1; // 标记为断联
    }
    
    return rec_data.comm_status;
}

/**
 * @brief 
 * 
 */
void MODBUS_USART_IRQHandler(void)
{
    uint8_t byte; 
    
    if(USART_GetITStatus(MODBUS_USARTx, USART_IT_RXNE) == SET)
    {        
        if(rec_data.rec_idle_flag == 0)
        {
            byte = USART_ReceiveData(MODBUS_USARTx);
            rec_data.rec_buf[rec_data.rec_index++] = byte;            
            if(rec_data.rec_index >= MODBUS_REC_BUF_SIZE) 
                rec_data.rec_index = 0;
                
            ModbusDriver_UpdateTimestamp(xTaskGetTickCount());
        }
            
        USART_ClearITPendingBit(MODBUS_USARTx, USART_IT_RXNE);    
    }
    
    if(USART_GetITStatus(MODBUS_USARTx, USART_IT_IDLE) == SET)
    {
        USART3->SR;
        USART3->DR;
        rec_data.rec_idle_flag = 1;
        ModbusDriver_UpdateTimestamp(xTaskGetTickCount());
    }
    
    // if(USART_GetFlagStatus(MODBUS_USARTx, USART_IT_ORE) != RESET)
    // {
    //     USART_ClearFlag(MODBUS_USARTx, USART_FLAG_ORE);
    //     USART_ReceiveData(MODBUS_USARTx);            
    // }
}
