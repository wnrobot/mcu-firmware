/**
 * @file bsp_can_handler.c
 * @author 未农 (wn)
 * @brief 
 * @version 0.1
 * @date 2025-04-24
 * 
 * @copyright Copyright (c) 2025
 * 
 */

/********************************** Includes *********************************/
#include "bsp_motor_handler.h"
#include "can_queue.h"

#include <stdint.h>

/********************************** Defines **********************************/


/********************************** Variables ********************************/
motor_info_t motor_infos[MOTOR_NUM] = {
	{.id = Right_Wheel_ID, .state = MOTOR_STATE_UNKNOWN},
    {.id = Left_Wheel_ID, .state = MOTOR_STATE_UNKNOWN},
};

static motor_driver_t motor_drivers[MOTOR_NUM];

/********************************** Functions ********************************/
motor_driver_t* get_motor_drivers_p(void)
{
	return &motor_drivers[0];
}

void motor_register(void)
{
    for (int i = 0; i < MOTOR_NUM; ++i)
        motor_driver_create(&motor_drivers[i], &motor_infos[i]);
}

//can 的接收函数
void ican_rec_analyse(CanRxMsg * RxMessage)
{
    if((RxMessage->RTR == CAN_RTR_DATA) && (RxMessage->IDE == CAN_Id_Standard))
    {
		motor_driver_t *target_motor = NULL;
        switch (RxMessage->StdId)
        {
            case 0x580 + Right_Wheel_ID: target_motor = &motor_drivers[0]; break;  
            case 0x580 + Left_Wheel_ID: target_motor = &motor_drivers[1]; break;  
            case 0x180 + Right_Wheel_ID: target_motor = &motor_drivers[0]; break;  
            case 0x180 + Left_Wheel_ID: target_motor = &motor_drivers[1]; break;  
            case 0x280 + Right_Wheel_ID: target_motor = &motor_drivers[0]; break;  
            case 0x280 + Left_Wheel_ID: target_motor = &motor_drivers[1]; break;  

			default: return;
        }
        if (!target_motor) return;

        if(RxMessage->DLC == 8) 
        {
            uint8_t cmd = RxMessage->Data[0];
            uint16_t index = (uint16_t)(RxMessage->Data[1] | (RxMessage->Data[2] << 8));
            switch(cmd)
            {
                case 0x43:
                    if(index == 0x6069)
                    {
                        int32_t val = (uint32_t)RxMessage->Data[4] |
                                ((uint32_t)RxMessage->Data[5] << 8) |
                                ((uint32_t)RxMessage->Data[6] << 16) |
                                ((uint32_t)RxMessage->Data[7] << 24);
                        target_motor->update_speed(target_motor, val);
                    }
                    else if(index == 0x6063)
                    {
                        int32_t val = (uint32_t)RxMessage->Data[4] |
                                ((uint32_t)RxMessage->Data[5] << 8) |
                                ((uint32_t)RxMessage->Data[6] << 16) |
                                ((uint32_t)RxMessage->Data[7] << 24);
                        target_motor->update_encoder(target_motor, val);
                    }
                case 0x4B:
                    if(index == 0x6041)
                    {
                        uint16_t value = (uint16_t)(RxMessage->Data[4] | 
                                                    (RxMessage->Data[5] << 8));
                        target_motor->update_state(target_motor, (uint16_t)value);
                    }
//                    else if(index == 0x1001)
//                    {
//                        target_motor->update_err(target_motor, (uint16_t)value);
//                    }
                case 0x4F:
                    break;

                default:
                    break;
            }            
        }
        else if(RxMessage->DLC == 6)
        {
            uint16_t status = (uint16_t)(RxMessage->Data[0] | (RxMessage->Data[1] << 8));
            int32_t val = (int32_t)(RxMessage->Data[2] | 
                                    (RxMessage->Data[3] << 8) | 
                                    (RxMessage->Data[4] << 16) | 
                                    (RxMessage->Data[5] << 24));
			target_motor->update_state(target_motor, status);								
			// target_motor->update_encoder(target_motor, val);
			target_motor->update_speed(target_motor, val);
        }
    }
}
