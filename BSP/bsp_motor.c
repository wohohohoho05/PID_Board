#include "bsp_motor.h"

int16_t cnt;
int16_t pos;

extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim3;

PID_t Motor_PID;
float Motor_PID_Parameter[3] = {0.4, 0.3, 0};

void Motor_Init(void) {
  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
  HAL_TIM_Encoder_Start(&htim3, TIM_CHANNEL_ALL);
  PID_Init(&Motor_PID, Motor_PID_Parameter, 100.0, 100.0);
}

void Get_CNT(void) {
  cnt = __HAL_TIM_GetCounter(&htim3);
  pos += cnt;
  __HAL_TIM_SET_COUNTER(&htim3, 0);
}

void Set_Motor_PWM(int8_t pwm) {
  if (pwm >= 0) {
    HAL_GPIO_WritePin(AIN1_GPIO_Port, AIN1_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(AIN2_GPIO_Port, AIN2_Pin, GPIO_PIN_RESET);
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, pwm);
  } else {
    HAL_GPIO_WritePin(AIN1_GPIO_Port, AIN1_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(AIN2_GPIO_Port, AIN2_Pin, GPIO_PIN_SET);
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, -pwm);
  }
}