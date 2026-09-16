/**
 * @file can_queue.c
 * @author 未农 (wn)
 * @brief 
 * @version 0.1
 * @date 2025-04-24
 * 
 * @copyright Copyright (c) 2025
 * 
 */

/********************************** Includes *********************************/
#include "can_queue.h"
#include <string.h>

/********************************** Defines **********************************/


/********************************** Variables ********************************/
static CANBUS_QUEUE_INFO canbus_queue;// 定义canbus的队列

/********************************** Functions ********************************/
uint8_t start_canbus_queue_send(CANBUS_QUEUE_INFO* queue_p);

CANBUS_QUEUE_INFO * get_canbus_queue_p(void)
{
    return &canbus_queue;
}

/**
 * @brief 初始化结构体
 * 
 * @param queue_p 
 * @return uint8_t 
 */
uint8_t  init_canbus_queue(CANBUS_QUEUE_INFO* queue_p)
{
    if(queue_p != NULL)
    {
        queue_p->head = queue_p->tail = 0;
        queue_p->state = CAN_QUEUE_IDLE;
        queue_p->mutex = xSemaphoreCreateMutex();

        can_init();  //初始化 CAN 硬件

        return 0;
    }

    return 1;
}

/**
 * @brief 向队列中插入一个待发送帧
 * 
 * @param queue_p 
 * @param cantx_p 
 * @return uint8_t 
 */
uint8_t  insert_can_queue_tail(CANBUS_QUEUE_INFO* queue_p, CanTxMsg * cantx_p )
{
    if (xSemaphoreTake(queue_p->mutex, portMAX_DELAY) == pdTRUE) //获取锁
    {
        if ((queue_p->tail + 1) % CAN_QUEUE_NUM == queue_p->head) 
        {
            xSemaphoreGive(queue_p->mutex);
            return 1;  // 队列满
        } 

        queue_p->can_tx_str[queue_p->tail] = *cantx_p;
        queue_p->tail = (queue_p->tail + 1) % CAN_QUEUE_NUM;

        if (queue_p->state == CAN_QUEUE_IDLE)
            start_canbus_queue_send(queue_p);

        xSemaphoreGive(queue_p->mutex);
        return 0;
    } 

    return 2; // 互斥锁获取失败
}

/**
 * @brief 删除队列头，出队列
 * 
 * @param queue_p 
 * @return uint8_t 
 */
uint8_t  delet_can_queue_head(CANBUS_QUEUE_INFO* queue_p)
{
    if (queue_p->head != queue_p->tail)
        queue_p->head = (queue_p->head + 1) % CAN_QUEUE_NUM;
    else
        return 1;
    return 0;

}

/**
 * @brief Get the can queue head p object
 * 
 * @param queue_p 
 * @return CanTxMsg* 
 */
CanTxMsg * get_can_queue_head_p(CANBUS_QUEUE_INFO* queue_p)
{
    if (queue_p->head == queue_p->tail) 
        return NULL;

    return &queue_p->can_tx_str[queue_p->head];
}

/**
 * @brief 发送帧
 * 
 * @param queue_p 
 * @return uint8_t 
 */
uint8_t start_canbus_queue_send(CANBUS_QUEUE_INFO* queue_p)
{
    if ((queue_p->head != queue_p->tail) && (queue_p->state == CAN_QUEUE_IDLE))
    {
        queue_p->state = CAN_QUEUE_BUSY;
        return (CAN_Transmit(CAN1, &queue_p->can_tx_str[queue_p->head]) == CAN_TxStatus_Ok) ? 0 : 2;
    }

    return 1;
}

/**
 * @brief can发送中断调用
 * 
 * @param queue_p 
 * @return uint8_t 
 */
uint8_t can_queue_send_irq(CANBUS_QUEUE_INFO* queue_p)
{
    delet_can_queue_head(queue_p);
    queue_p->state = CAN_QUEUE_IDLE;

    if (queue_p->head != queue_p->tail)
        return start_canbus_queue_send(queue_p);

    return 0;
}

/**
 * @brief 
 * 
 * @param CANopen_ID 
 * @param CANopen_mode 
 */
void Control_Mode_SET(uint8_t CANopen_ID, uint8_t CANopen_mode)
{
    CanTxMsg TxMes1;
	TxMes1.StdId = 0x600 + CANopen_ID;	    //	标准标识符ID
	TxMes1.IDE = CAN_Id_Standard; 			//	使用标准帧
	TxMes1.RTR = CAN_RTR_Data;				//	消息类型为数据
	TxMes1.DLC = 5;		                	// 	报文帧长度

	TxMes1.Data[0]= 0x2F;  			        
	TxMes1.Data[1]= 0x60;  			       
	TxMes1.Data[2]= 0x60;  
	TxMes1.Data[3]= 0x00;  
	TxMes1.Data[4]= (uint8_t)(CANopen_mode & 0xff); //	控制模式

	insert_can_queue_tail(get_canbus_queue_p(),&TxMes1);
}

/**
 * @brief 
 * 
 * @param CANopen_ID 
 */
void CANopen_NMT(uint8_t cmd, uint8_t CANopen_ID)
{
    CanTxMsg TxMes1;
	TxMes1.StdId = 0x000;	    //	标准标识符ID
	TxMes1.IDE = CAN_Id_Standard; 			//	使用标准帧
	TxMes1.RTR = CAN_RTR_Data;				//	消息类型为数据
	TxMes1.DLC = 2;		                	// 	报文帧长度

	TxMes1.Data[0]= cmd;  			       
	TxMes1.Data[1]= CANopen_ID;  			        

	insert_can_queue_tail(get_canbus_queue_p(),&TxMes1);
}

/**
 * @brief 
 * 
 * @param CANopen_ID 
 * @param CMD 
 * @param Index 
 * @param SubIndex 
 * @param DATA 
 */
void SDO_Write_Data1(uint8_t CANopen_ID, uint16_t Index, uint8_t SubIndex, uint8_t DATA)
{
    CanTxMsg TxMes1;
	TxMes1.StdId = 0x600 + CANopen_ID;	    //	标准标识符ID
	TxMes1.IDE = CAN_Id_Standard; 			//	使用标准帧
	TxMes1.RTR = CAN_RTR_Data;				//	消息类型为数据
	TxMes1.DLC = 5;		                	// 	报文帧长度

	TxMes1.Data[0]= 0x2f;  			        
	TxMes1.Data[1]= (uint8_t)(Index & 0xFF);
	TxMes1.Data[2]= (uint8_t)(Index >> 8 & 0xFF);
	TxMes1.Data[3]= SubIndex;
	TxMes1.Data[4]= DATA;

	insert_can_queue_tail(get_canbus_queue_p(),&TxMes1);
}

void SDO_Write_Data2(uint8_t CANopen_ID, uint16_t Index, uint8_t SubIndex, uint16_t DATA)
{
    CanTxMsg TxMes1;
	TxMes1.StdId = 0x600 + CANopen_ID;	    //	标准标识符ID
	TxMes1.IDE = CAN_Id_Standard; 			//	使用标准帧
	TxMes1.RTR = CAN_RTR_Data;				//	消息类型为数据
	TxMes1.DLC = 6;		                	// 	报文帧长度

	TxMes1.Data[0]= 0x2b;  			        
	TxMes1.Data[1]= (uint8_t)(Index & 0xFF);
	TxMes1.Data[2]= (uint8_t)(Index >> 8 & 0xFF);
	TxMes1.Data[3]= SubIndex;
	TxMes1.Data[4]= (uint8_t)(DATA & 0xFF);
	TxMes1.Data[5]= (uint8_t)(DATA >> 8 & 0xFF);

	insert_can_queue_tail(get_canbus_queue_p(),&TxMes1);
}

void SDO_Write_Data4(uint8_t CANopen_ID, uint16_t Index, uint8_t SubIndex, int32_t DATA)
{
    CanTxMsg TxMes1;
	TxMes1.StdId = 0x600 + CANopen_ID;	    //	标准标识符ID
	TxMes1.IDE = CAN_Id_Standard; 			//	使用标准帧
	TxMes1.RTR = CAN_RTR_Data;				//	消息类型为数据
	TxMes1.DLC = 8;		                	// 	报文帧长度

	TxMes1.Data[0]= 0x23;  			        
	TxMes1.Data[1]= (uint8_t)(Index & 0xFF);
	TxMes1.Data[2]= (uint8_t)(Index >> 8 & 0xFF);
	TxMes1.Data[3]= SubIndex;
	TxMes1.Data[4]= (uint8_t)(DATA & 0xFF);
	TxMes1.Data[5]= (uint8_t)(DATA >> 8 & 0xFF);
	TxMes1.Data[6]= (uint8_t)(DATA >> 16 & 0xFF);
	TxMes1.Data[7]= (uint8_t)(DATA >> 24 & 0xFF);

	insert_can_queue_tail(get_canbus_queue_p(),&TxMes1);
}

void SDO_Read_Data4(uint8_t CANopen_ID, uint16_t Index, uint8_t SubIndex)
{
    CanTxMsg TxMes1;
	TxMes1.StdId = 0x600 + CANopen_ID;	    //	标准标识符ID
	TxMes1.IDE = CAN_Id_Standard; 			//	使用标准帧
	TxMes1.RTR = CAN_RTR_Data;				//	消息类型为数据
	TxMes1.DLC = 5;		                	// 	报文帧长度

	TxMes1.Data[0]= 0x40;
	TxMes1.Data[1]= (uint8_t)(Index & 0xFF);
	TxMes1.Data[2]= (uint8_t)(Index >> 8 & 0xFF);
	TxMes1.Data[3]= SubIndex;
	TxMes1.Data[4]= 0x00;

	insert_can_queue_tail(get_canbus_queue_p(),&TxMes1);
}

void RPDO1_Write_Cmd_Data4(uint8_t CANopen_ID, int32_t DATA)
{
    CanTxMsg TxMes1;
	TxMes1.StdId = 0x200 + CANopen_ID;	    //	标准标识符ID
	TxMes1.IDE = CAN_Id_Standard; 			//	使用标准帧
	TxMes1.RTR = CAN_RTR_Data;				//	消息类型为数据
	TxMes1.DLC = 4;		                	// 	报文帧长度

    TxMes1.Data[0] = (uint8_t)(DATA & 0xFF);
    TxMes1.Data[1] = (uint8_t)(DATA >> 8 & 0xFF);
    TxMes1.Data[2] = (uint8_t)(DATA >> 16 & 0xFF);
    TxMes1.Data[3] = (uint8_t)(DATA >> 24 & 0xFF);

	insert_can_queue_tail(get_canbus_queue_p(),&TxMes1);
}

void RPDO2_Write_Cmd_Data4(uint8_t CANopen_ID, int32_t DATA)
{
    CanTxMsg TxMes1;
	TxMes1.StdId = 0x300 + CANopen_ID;	    //	标准标识符ID
	TxMes1.IDE = CAN_Id_Standard; 			//	使用标准帧
	TxMes1.RTR = CAN_RTR_Data;				//	消息类型为数据
	TxMes1.DLC = 4;		                	// 	报文帧长度

    TxMes1.Data[0] = (uint8_t)(DATA & 0xFF);
    TxMes1.Data[1] = (uint8_t)(DATA >> 8 & 0xFF);
    TxMes1.Data[2] = (uint8_t)(DATA >> 16 & 0xFF);
    TxMes1.Data[3] = (uint8_t)(DATA >> 24 & 0xFF);

	insert_can_queue_tail(get_canbus_queue_p(),&TxMes1);
}

void PDO_Write_Cmd_Data6(uint8_t CANopen_ID, uint16_t rpdo1, int32_t rpdo2)
{
    CanTxMsg TxMes1;
	TxMes1.StdId = 0x200 + CANopen_ID;	    //	标准标识符ID
	TxMes1.IDE = CAN_Id_Standard; 			//	使用标准帧
	TxMes1.RTR = CAN_RTR_Data;				//	消息类型为数据
	TxMes1.DLC = 6;		                	// 	报文帧长度

    TxMes1.Data[0] = rpdo1 & 0xFF;
    TxMes1.Data[1] = (rpdo1 >> 8) & 0xFF;
    TxMes1.Data[2] = (uint8_t)(rpdo2 & 0xFF);
    TxMes1.Data[3] = (uint8_t)(rpdo2 >> 8 & 0xFF);
    TxMes1.Data[4] = (uint8_t)(rpdo2 >> 16 & 0xFF);
    TxMes1.Data[5] = (uint8_t)(rpdo2 >> 24 & 0xFF);

	insert_can_queue_tail(get_canbus_queue_p(),&TxMes1);
}
