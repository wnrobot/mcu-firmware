#ifndef _BSP_ULTRASONIC_DRIVER_H_
#define _BSP_ULTRASONIC_DRIVER_H_

#include "main.h"
#include "stm32f10x_it.h" 

#define COMBINE_HEX(high, low) ((uint16_t)(((uint16_t)(high) << 8) | (low)))

#define F_ID 1
#define B_ID 2
#define L_ID 3
#define R_ID 4

#define STOP_DISTANCE_LOW     0xFA
#define STOP_DISTANCE_HIGH    0x12C

#define CMD_READ              0x03
#define CMD_WRITE             0x06

#define PROCESSED_DISTANCE    0x0100
#define RAW_DISTANCE          0x0101
#define TEMPERATURE           0x0102
#define REFLEC_TIME           0x010A

#define SLAVE_ADDR            0x0200

typedef struct
{
	uint8_t ID;
	volatile uint8_t islimit;
	uint16_t processed_data, raw_data;	//mm
}ultrasonic_info_s;

extern ultrasonic_info_s f_ultrasonic;
extern ultrasonic_info_s b_ultrasonic;
extern ultrasonic_info_s l_ultrasonic;
extern ultrasonic_info_s r_ultrasonic;

extern void ultrasonic_rec(void);
extern void get_processed_data(void);

#endif
