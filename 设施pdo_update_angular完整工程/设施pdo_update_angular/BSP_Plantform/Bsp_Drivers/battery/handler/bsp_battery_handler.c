/**
 * @file bsp_battery_handler.c
 * @author 未农 (wn)
 * @brief 
 * @version 0.1
 * @date 2025-04-24
 * 
 * @copyright Copyright (c) 2025
 * 
 */

/********************************** Includes *********************************/
#include "bsp_battery_handler.h"

#include <string.h>
#include "FreeRTOS.h"
#include "task.h"

/********************************** Defines **********************************/


/********************************** Variables ********************************/
 BATTERY_INFO battery = {0};

/********************************** Functions ********************************/
const BATTERY_INFO* BatteryHandler_GetBatteryInfo(void)
{
    return &battery;
}

void BatteryHandler_Init(void)
{
    memset(&battery, 0, sizeof(BATTERY_INFO));
}

uint8_t BatteryHandler_CheckConnection(void)
{
    uint8_t driver_status = ModbusDriver_CheckCommStatus();
    
    if(driver_status)
    {
        battery.comm_fault = 1;
    }
    else
    {
        // 额外检查电池数据是否长时间未更新
        uint32_t current_time = xTaskGetTickCount();
        if((current_time - battery.last_comm_time) > pdMS_TO_TICKS(MODBUS_TIMEOUT_MS * 2))
        {
            battery.comm_fault = 1;
        }
        else
        {
            battery.comm_fault = 0;
        }
    }
    
    return battery.comm_fault;
}

void BatteryHandler_AnalyzeFrame(void)
{
    ModbusRecData* rec_data = ModbusDriver_GetRecData();
    
    if(rec_data->rec_idle_flag == 1 && 
       rec_data->rec_buf[0] == 0xdd && 
       rec_data->rec_buf[50] == 0x77 && 
       rec_data->rec_index == 51)
    {
        battery.voltage[0] = rec_data->rec_buf[12];
        battery.voltage[1] = rec_data->rec_buf[13];    
        battery.electricity[0] = rec_data->rec_buf[14];
        battery.electricity[1] = rec_data->rec_buf[15];        
        battery.soc[0] = rec_data->rec_buf[18];
        battery.soc[1] = rec_data->rec_buf[19];    
        battery.cycle_index = rec_data->rec_buf[20] << 8 | rec_data->rec_buf[21];
        battery.status = rec_data->rec_buf[29];

        if(battery.status & 0x08)
            battery.current_status = 0;
        else if(battery.status & 0x04)
            battery.current_status = 1;    

        battery.current_voltage = (battery.voltage[0] << 8 | battery.voltage[1]) * 0.01f;
        battery.current_i = (battery.electricity[0] << 8 | battery.electricity[1]) * 0.01f;
        battery.remain_capacity = battery.soc[0] << 8 | battery.soc[1];
        
        // 更新最后通信时间
        battery.last_comm_time = xTaskGetTickCount();
        battery.comm_fault = 0;
    }
    
    rec_data->rec_idle_flag = 0;        
    memset(rec_data->rec_buf, 0, sizeof(rec_data->rec_buf));
    rec_data->rec_index = 0;            
}

uint8_t BatteryHandler_SendVoltageQuery(void)
{
    uint8_t b_str[9] = {
        0xdd, 0x0d, 0x03, 0x03, 0x01, 0x00, 0x15, 0xf8, 0x77};
    
    Modbus_SendBuf(b_str, sizeof(b_str));
    
    return 0;
}
