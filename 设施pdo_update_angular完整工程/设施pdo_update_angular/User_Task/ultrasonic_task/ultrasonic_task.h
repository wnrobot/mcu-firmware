#ifndef _ULTRASONIC_TASK_H_
#define _ULTRASONIC_TASK_H_

#include "FreeRTOS.h"
#include "task.h"

#include "bsp_ultrasonic_driver.h"

extern void Ultrasonic_Task(void *pvParameters);

#endif
