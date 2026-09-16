#ifndef _DISPLAY_H
#define _DISPLAY_H

/********************************** Includes *********************************/
#include <stdint.h>

/********************************** Defines **********************************/


/********************************** Variables ********************************/
typedef struct
{
	uint8_t moniter_state; 	// 0-off 1-on
	uint8_t moniter_mode; 	//  0-stop  2-charge 3-stop_charge
	uint8_t uart_connect_flag;
}DISPLAY_INFO;

/********************************** Functions ********************************/
DISPLAY_INFO * get_uart4_display(void);

void ShowTask(void *pvParameters);

#endif
