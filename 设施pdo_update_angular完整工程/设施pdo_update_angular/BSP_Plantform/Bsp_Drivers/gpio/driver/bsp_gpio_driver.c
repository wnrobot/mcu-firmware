/**
 * @file bsp_gpio_driver.c
 * @author 未农 (wn)
 * @brief 
 * @version 0.1
 * @date 2025-04-24
 * 
 * @copyright Copyright (c) 2025
 * 
 */

/********************************** Includes *********************************/
#include "bsp_gpio_driver.h"

/********************************** Defines **********************************/


/********************************** Variables ********************************/
typedef struct 
{
	GPIO_TypeDef* port;
	uint16_t pin;
	uint8_t active_low;
	uint8_t* target_flag;
}gpio_input_cfg_t;

static input_status_t input_status = {0};

static const gpio_input_cfg_t gpio_inputs[] = {
	{ GPIOE, GPIO_Pin_7, 0, &input_status.emergency_flag }, // 高电平有效
	{ GPIOE, GPIO_Pin_8, 1, &input_status.limit_a },        // 低电平有效
	{ GPIOE, GPIO_Pin_9, 1, &input_status.limit_b },        // 低电平有效
};

/********************************** Functions ********************************/
void input_driver_update_10ms(void)
{
	for (int i = 0; i < sizeof(gpio_inputs)/sizeof(gpio_inputs[0]); ++i)
	{
		uint8_t raw = GPIO_ReadInputDataBit(gpio_inputs[i].port, gpio_inputs[i].pin);
		*(gpio_inputs[i].target_flag) = gpio_inputs[i].active_low ? !raw : raw;
	}
}

const input_status_t* input_driver_get_status(void)
{
	return &input_status;
}

void relay_gpio_con(uint8_t push_mode)
{
	if(push_mode == 0)
	{
		GPIO_ResetBits(GPIOB,GPIO_Pin_1);
	}
	else if(push_mode == 1)
	{
		GPIO_SetBits(GPIOB,GPIO_Pin_1);
	}		
}
