/**
 * @file can_queue.h
 * @author 未农 (wn)
 * @brief 
 * @version 0.1
 * @date 2025-04-24
 * 
 * @copyright Copyright (c) 2025
 * 
 */

#ifndef __CAN_QUEUE_H__
#define __CAN_QUEUE_H__

/********************************** Includes *********************************/
#include <stdint.h>
#include "can.h"

#include "FreeRTOS.h"
#include "semphr.h"

/********************************** Defines **********************************/
#define  CAN_QUEUE_NUM    50   

 
/********************************** Variables ********************************/
typedef enum 
{
    CAN_QUEUE_IDLE = 0,
    CAN_QUEUE_BUSY
} CAN_QUEUE_STATE;

typedef struct 
{
    CanTxMsg can_tx_str[CAN_QUEUE_NUM];
    uint8_t head, tail;
    uint8_t state;
    SemaphoreHandle_t mutex;
} CANBUS_QUEUE_INFO;

/********************************** Functions ********************************/
CANBUS_QUEUE_INFO * get_canbus_queue_p(void);
uint8_t  init_canbus_queue(CANBUS_QUEUE_INFO* queue_p);
uint8_t  insert_can_queue_tail(CANBUS_QUEUE_INFO* queue_p, CanTxMsg * cantx_p);
uint8_t can_queue_send_irq(CANBUS_QUEUE_INFO* queue_p);

void Control_Mode_SET(uint8_t CANopen_ID, uint8_t CANopen_mode);
void CANopen_NMT(uint8_t cmd, uint8_t CANopen_ID);

void SDO_Write_Data1(uint8_t CANopen_ID, uint16_t Index, uint8_t SubIndex, uint8_t DATA);
void SDO_Write_Data2(uint8_t CANopen_ID, uint16_t Index, uint8_t SubIndex, uint16_t DATA);
void SDO_Write_Data4(uint8_t CANopen_ID, uint16_t Index, uint8_t SubIndex, int32_t DATA);
void SDO_Read_Data4(uint8_t CANopen_ID, uint16_t Index, uint8_t SubIndex);

void RPDO1_Write_Cmd_Data4(uint8_t CANopen_ID, int32_t DATA);
void RPDO2_Write_Cmd_Data4(uint8_t CANopen_ID, int32_t DATA);
void PDO_Write_Cmd_Data6(uint8_t CANopen_ID, uint16_t rpdo1, int32_t rpdo2);

#endif /* __CAN_QUEUE_H__ */
