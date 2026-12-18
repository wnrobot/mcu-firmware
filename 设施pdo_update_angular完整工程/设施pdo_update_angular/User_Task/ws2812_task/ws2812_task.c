/**
 * @file ws2812_task.c
 * @author 
 * @brief 
 * @version 0.1
 * @date 2025-04-24
 * 
 * @copyright Copyright (c) 2025
 * 
 */

/********************************** Includes *********************************/
#include "ws2812_task.h"
#include "bsp_ws2812_driver.h"
#include "control_task.h"
#include "bsp_battery_handler.h"

#include "FreeRTOS.h"
#include "task.h"

/********************************** Defines **********************************/


/********************************** Variables ********************************/


/********************************** Functions ********************************/
void WS2812_Task(void *pvParameters)
{
    uint32_t lastWakeTime = xTaskGetTickCount();
	uint16_t cnt = 0;

    while(1)
    {
			//ws2811_all_same_color(255, 0, 0);

		const BATTERY_INFO* battery_info = BatteryHandler_GetBatteryInfo();
		const ROBOT_MODE_T* robot_mode = get_robot_mode_p();
		const ROBOT_INFO* robot_info = get_robot_p();
			
		if(robot_mode->robot_mode_sub == SUB_CHARGE)
		{
			if(battery_info->current_status == 1)
			{
				if(battery_info->remain_capacity > 9500)
				{
					ws2811_all_same_color(RGB_GREEN);
					//ws2812_AllOpen(0,180,0);		//绿灯
				}
				else
				{
					ws2811_all_same_color(RGB_RED);
					//ws2812_AllOpen(180,0,0);		//红灯						
				}
			}
		}
		else
		{
			if(robot_mode->robot_mode_main == MODE_READY)
			{
				if(battery_info->current_status == 1)
				{
					if(battery_info->remain_capacity > 9500)
					{
						ws2811_all_same_color(RGB_GREEN);
						//ws2812_AllOpen(0,200,0);		//绿灯
					}
					else
					{
						ws2811_all_same_color(RGB_RED);
						//ws2812_AllOpen(200,0,0);		//红灯						
					}
				}
				else
					//ws2811_ring(0, 7, WS2811_RING_DIR_S_TO_B, RGB_YELLOW);
					//ws2811_fade(0, 2, RGB_YELLOW);
				  //ws2811_twinkle(0, 7, RGB_YELLOW);
					ws2811_all_same_color(RGB_YELLOW);
					//ws2812_AllOpen(200,200,0);//黄灯
			}
			else if(robot_mode->robot_mode_main == MODE_EMERGENCY)
			{
				cnt ++;
				if(cnt >= 10)
				{
					ws2811_all_same_color(RGB_NONE);
					//ws2812_AllOpen(0,0,0);
					if(cnt >= 20)
						cnt = 0;
				}
				else
				{
					ws2811_all_same_color(RGB_RED);
					//ws2812_AllOpen(200,0,0);		//红灯				
				}
			}
			else if(robot_mode->robot_mode_main == MODE_REMOTE)
			{
				if(battery_info->current_status == 1)
				{
					if(battery_info->remain_capacity > 9500)
					{
						ws2811_all_same_color(RGB_GREEN);
						//ws2812_AllOpen(0,200,0);		//绿灯
					}
					else
					{
						ws2811_all_same_color(RGB_RED);
						//ws2812_AllOpen(200,0,0);		//红灯						
					}
				}
				else
					ws2811_all_same_color(RGB_GREEN);
					//ws2812_AllOpen(0, 200, 0);		//绿灯
			}
			else if(robot_mode->robot_mode_main == MODE_DISPLAY)
			{
				if(battery_info->current_status == 1)
				{
					if(battery_info->remain_capacity > 9500)
					{
						ws2811_all_same_color(RGB_GREEN);
						//ws2812_AllOpen(0,200,0);		//绿灯
					}
					else
					{
						ws2811_all_same_color(RGB_RED);
						//ws2812_AllOpen(200,0,0);		//红灯						
					}
				}
				else
					ws2811_all_same_color(RGB_BLUE);
					//ws2812_AllOpen(0,0,200);	//蓝色					
			}		
		}

//			if (robot_info->robot_current_dir == DIR_LEFT)
//			{
//				ws2811_twinkle(0, 3, RGB_YELLOW);
//			}
//			
//			else if (robot_info->robot_current_dir == DIR_RIGHT)
//			{
//				ws2811_twinkle(4, 7, RGB_YELLOW);
//			}
//			
//			else if (robot_info->robot_current_dir == DIR_ROTATE)
//			{
//				ws2811_twinkle(0, 7, RGB_YELLOW);
//			}
			
			
			ws2811_show();
			
		vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(10)); 
    }
}  
