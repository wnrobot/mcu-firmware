/**
 ******************************************************************************
 * File Name          : display.c
 * Description        : 
 ******************************************************************************
 * @attention
 * 
 ******************************************************************************
 */

/********************************** Includes *********************************/
#include "display_task.h"
#include "bsp_display_driver.h"
#include "control_task.h"
#include "bsp_battery_handler.h"
#include "user_function.h"

#include "FreeRTOS.h"
#include "task.h"

#include <string.h>

/********************************** Defines **********************************/


/********************************** Variables ********************************/
static DISPLAY_INFO uart4_display = {0};

/********************************** Functions ********************************/
void Display_DataAnalyze(void);

DISPLAY_INFO * get_uart4_display(void)
{
	return &uart4_display;
}

/**
  * @brief  
  * @param 	void
  * @retval None
  */
void ShowTask(void *pvParameters)
{
    uint32_t lastWakeTime = xTaskGetTickCount();
    while(1)
    {
		Display_DataAnalyze();			//数据解析		 
		vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(500)); 
    }
}  

uint8_t uart4_answer_read_data01(void)
{
    const BATTERY_INFO* battery_info = BatteryHandler_GetBatteryInfo();
	const ROBOT_MODE_T* robot_mode = get_robot_mode_p();

    uint8_t  str[14] = {0};
    str[0] = 0xa0;
    str[1] = 0x0a;
    str[2] = 0x55;
    str[3] = 0x01;
    //	数据域开始
    str[4] = robot_mode->robot_mode_main;         // 机器人主状态
    str[5] =robot_mode->robot_mode_sub;			// 机器人子状态
    str[6] = battery_info->voltage[0];  //	电池电压高8，询问电池
    str[7] = battery_info->voltage[1];	//	电池电压低8，询问电池
    str[8] = battery_info->soc[0];	//	电池电量百分比
    str[9] = battery_info->soc[1];
    str[10] = battery_info->current_status;  //0 放电 1 充电
    str[11] = battery_info->electricity[0]; 
    str[12] = battery_info->electricity[1]; 
    //	校验位
    str[13] = Serial_checksum(str, 13);
    //	数据发送
    uart4_send_str(str,14);	
    return 0;
}

void Display_DataAnalyze(void)
{
	uint8_t sum;
	
	UART4_REC_BUF * display_data = display_getData_p();

	if(display_data->rec_idle_flag == 1)
	{
		sum = Serial_checksum(display_data->rec_buf, 13);
		if(sum == display_data->rec_buf[13])
		{
			if(display_data->rec_buf[0] == 0xa0 && display_data->rec_buf[1] == 0x0a)
			{
				if(display_data->rec_buf[2] == 0x55)//发送数据
				{
					uart4_answer_read_data01();
				}
				else if(display_data->rec_buf[2] == 0xaa) //接收数据
				{
					if(display_data->rec_buf[4] == 1)
					{
						uart4_display.moniter_state = 1; 	// 0-off 1-on

						switch(display_data->rec_buf[5])// 电机模式0-stop 1-mag 2-charge	
						{
							case 0x00:
								uart4_display.moniter_mode = 0;		//停止
								break;
							case 0x02:
								uart4_display.moniter_mode = 2;	//充电
								break;
							case 0x03:
								uart4_display.moniter_mode = 3;//停止充电
								break;
						}
					}
				}	
			}			
		}
		
		display_data->rec_idle_flag = 0;		
		memset(display_data->rec_buf, 0, sizeof(display_data->rec_buf));
		display_data->rec_index = 0;			
	}
}
