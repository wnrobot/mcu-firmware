/**
 * @file bsp_display_driver.h
 * @author 未农 (wn)
 * @brief 
 * @version 0.1
 * @date 2025-04-25
 * 
 * @copyright Copyright (c) 2025
 * 
 */

#ifndef __BSP_DISPLAY_DRIVER_H__
#define __BSP_DISPLAY_DRIVER_H__

/********************************** Includes *********************************/
#include <stdint.h>

/********************************** Defines **********************************/


/********************************** Variables ********************************/
typedef struct uart4_rec_buf
{
	uint8_t rec_buf[256];
	uint8_t rec_idle_flag;
	uint8_t rec_index;
}UART4_REC_BUF;

/********************************** Functions ********************************/
UART4_REC_BUF* display_getData_p(void);


#endif /* __BSP_DISPLAY_DRIVER_H__ */
