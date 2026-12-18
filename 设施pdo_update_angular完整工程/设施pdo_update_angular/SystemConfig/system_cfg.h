/**
 * @file system_cfg.h
 * @author your name (you@domain.com)
 * @brief 系统配置头文件
 * @version 0.1
 * @date 2023-08-01
 * 
 * @copyright Copyright (c) 2023
 * 
 */

#ifndef __SYSTEM_CFG_H__
#define __SYSTEM_CFG_H__

#include <stdio.h>

#define Version_facility	//水田

/********************************** Parameter ********************************/
/* PI */
#define PI										    (3.141592654f)

/*---------------------------------------------------------------------------*/
#ifdef Version_facility
	/* robot wheelbase(width) */
	#define WHEEL_WIDTH								(0.375f)
    /* robot radius */
    #define WHEEL_RADIUS						    (0.085f)
    /* Wheel diameter */
    #define WHEEL_DIAMETER							(0.17f)	
#endif /* Version2_0_CAR_LEN */

/*---------------------------------------------------------------------------*/
/* Wheel perimeter */
#define WHEEL_PERIMETER							(WHEEL_DIAMETER * PI)

/*---------------------------------------------------------------------------*/
/* motor encoder resolution */
#define MOTOR_POS								(5600.0f)
#define DRIVE_GEAR_RATIO                (10.0f)
/*---------------------------------------------------------------------------*/
/* 180° */
#define DEGREE_180								(180.0f)
/* Radian to angle */
#define CONVERT_RAD_TO_DEGREE					(DEGREE_180 / PI)
/* Angle to radian */
#define DEGREE_TO_CONVERT_RAD					(PI / DEGREE_180)
/* One minute */
#define MIN										(60.0f)
/* half of minute */
#define HALF_MINUTE								(MIN / 2.0f)

#define RPM_TO_ANGULAR(rpm)   ((rpm) * (2.0f * PI) / MIN)
#define ANGULAR_TO_RPM(w)     ((w)   * MIN / (2.0f * PI))

/* tangent */
#define EPSILON              0.001f
/********************************** CAN ID ***********************************/
#define  	Right_Wheel_ID                0x0001
#define  	Left_Wheel_ID                 0x0002

/*---------------------------------------------------------------------------*/
/* enable navigation debug */
#define DEBUG

#endif // __SYSTEM_CFG_H__
