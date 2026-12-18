#include "ultrasonic_task.h"

void Ultrasonic_Task(void *pvParameters)
{
	   u32 lastWakeTime = xTaskGetTickCount();
	
    while(1)
    {
		  get_processed_data();
        
			vTaskDelayUntil(&lastWakeTime, 10);
    }
}
