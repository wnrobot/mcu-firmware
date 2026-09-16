/**
 * @file drv_init.c
 * @author 未农 (wn)
 * @brief 
 * @version 0.1
 * @date 2025-04-24
 * 
 * @copyright Copyright (c) 2025
 * 
 */

/********************************** Includes *********************************/
#include "drv_init.h"

#include "uart_rtos.h"
#include "User_Init.h"
#include "can_queue.h"
#include "bsp_motor_handler.h"
#include "bsp_ibus_handler.h"
#include "bsp_ws2812_driver.h"

#include "wdt_task.h"
#include "uart_task.h"

#include "Debug.h"

/********************************** Defines **********************************/


/********************************** Variables ********************************/

/********************************** Functions ********************************/
void app_periph_init(void)
{
	init_canbus_queue(get_canbus_queue_p());//	CAN通讯初始化
	motor_register();
	
	uart_rtos_cfg_t cfg1 = {
        .uart_id       = DEV_UART1,
        .tx_period_ms  = 10,
        .rx_period_ms  = 20,
        .rx_chunk_max  = 256,
        .build_tx      = app_uart_build_tx,
        .on_rx         = app_uart_on_rx,
        .user_ctx      = NULL,
        .tx_task_stack_words = 256,
        .rx_task_stack_words = 256,
        .tx_task_prio  = tskIDLE_PRIORITY + 2,
        .rx_task_prio  = tskIDLE_PRIORITY + 2,
    };
    (void)uart_rtos_start(&cfg1);

	ibus_driver_init();
    ibus_driver_register_callback(ibus_callback);
	
#ifndef DEBUG
	wdt_monitor_init();
#endif /* DEBUG */	
}
