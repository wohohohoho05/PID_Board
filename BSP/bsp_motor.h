#ifndef __BSP_MOTOR_H__
#define __BSP_MOTOR_H__

#include "main.h"
#include "pid.h"

extern int16_t cnt;
extern int16_t pos;
extern PID_t Motor_PID;

void Motor_Init(void);
void Get_CNT(void);
void Set_Motor_PWM(int8_t pwm);

#endif