/**
 ******************************************************************************
 * File Name          : battery.c
 * Description        : 
 ******************************************************************************
 * @attention
 * 
 ******************************************************************************
 */

/********************************** Includes *********************************/
#include "battery_task.h"
#include "bsp_battery_handler.h"

#include "FreeRTOS.h"
#include "task.h"

/********************************** Defines **********************************/


/********************************** Variables ********************************/


/********************************** Functions ********************************/
// 实现检查连接函数
void ModbusTask_CheckConnection(void)
{
    if(BatteryHandler_CheckConnection())
    {
        
    }

}

void ModbusTask(void *pvParameters)
{
    uint32_t lastWakeTime = xTaskGetTickCount();
    while(1)
    {
        BatteryHandler_SendVoltageQuery();
        BatteryHandler_AnalyzeFrame();
        
        // 检查连接状态
        ModbusTask_CheckConnection();
        
		vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(2000)); 
    }
}

