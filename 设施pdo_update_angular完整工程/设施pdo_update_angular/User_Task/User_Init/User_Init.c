/**
 * @file User_Init.c
 * @author 未农 (wn)
 * @brief 
 * @version 0.1
 * @date 2025-04-24
 * 
 * @copyright Copyright (c) 2025
 * 
 */

/********************************** Includes *********************************/
#include "User_Init.h"
#include "motor_task.h"
#include "control_task.h"
#include "ibus_task.h" 
#include "uart_task.h"
#include "io_task.h"
#include "battery_task.h"
#include "ws2812_task.h"
#include "display_task.h"
#include "ultrasonic_task.h"
#include "wdt_task.h"
#include "drv_init.h"

#include "FreeRTOS.h"
#include "task.h"

#include "system_cfg.h"

/********************************** Defines **********************************/
#define STARTTASKSIZE 	256
#define STARTPRIOR		2

/********************************** Variables ********************************/
TaskHandle_t StartTask_Handle = NULL;//任务句柄
void StartTask(void *pvParameters);

/********************************** Functions ********************************/
void UserAppTask_Init(void)
{
	BaseType_t xReturn = pdPASS;
	
	xReturn = xTaskCreate(StartTask, "start",	STARTTASKSIZE, NULL, STARTPRIOR, &StartTask_Handle);
	if(xReturn == pdPASS)
		vTaskStartScheduler();//任务调度器
}

void StartTask(void *pvParameters)
{		
	app_periph_init();
	
	xTaskCreate(Robot_Speed_Task, "filter_speed", 128*2, NULL, 2, NULL);	
	xTaskCreate(ContronlTask, 	  "contronl", 	  128*4, NULL, 3, NULL);	
	xTaskCreate(Motor_Task, 	  "motor", 		  128*2, NULL, 2, NULL);
	xTaskCreate(WS2812_Task, 	"ws2812", 		  128*2, NULL, 2, NULL);
	xTaskCreate(ScramTask, 		  "scram", 		  128,   NULL, 2, NULL);
	xTaskCreate(ibusTask,		  "ibus", 		  128*2, NULL, 2, NULL);
	xTaskCreate(ModbusTask,    "modbus",   		  128*4, NULL, 2, NULL); 
	xTaskCreate(ShowTask,      "show",   		  128*4, NULL, 2, NULL); 
//	xTaskCreate(Ultrasonic_Task,      "Ultrasonic",   		  128*4, NULL, 2, NULL); 
	// uint16_t tem = xPortGetFreeHeapSize();

#ifndef DEBUG
	xTaskCreate(wdt_monitor_thread, "wdt_monitor", 128*2, NULL, 2, NULL);	
#endif /* DEBUG */	
	
	vTaskDelete(NULL);//删除任务
        
}

//void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
//{
//    (void)xTask; (void)pcTaskName;
//    taskDISABLE_INTERRUPTS();
//    for(;;);
//}

void vApplicationMallocFailedHook(void)
{
    taskDISABLE_INTERRUPTS();
    for(;;);
}

