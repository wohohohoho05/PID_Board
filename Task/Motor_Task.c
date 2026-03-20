#include "Motor_Task.h"
#include "FreeRTOS.h"
#include "task.h"

#include "bsp_motor.h"
#include "Key_Task.h"
#include "bsp_adc.h"

#include "pid.h"

#define SPEED_DIFF 5
#define CLIP(x, xmin, xmax) ((x)>(xmax)?(xmax):((x)<(xmin)?(xmin):(x)))

// int8_t speed = 0;
float speed = 0;
uint8_t encoder_cnt = 0;
int16_t speed_pid_out;

void Motor_Task(void const *argument) {
  const TickType_t task_freq = 40;

  Motor_Init();

  while(1) {
    if (key_state[1] == 0 && last_key_state[1] == 1) {
      speed += SPEED_DIFF;
      speed = CLIP(speed, -100, 100);
    } else if (key_state[0] == 0 && last_key_state[0] == 1) {
      speed -= SPEED_DIFF;
      speed = CLIP(speed, -100, 100);
    } else if (key_state[2] == 0 && last_key_state[2] == 1) {
      speed = 0;
    }
    Get_CNT();

    // float PID[3];
    // PID[0] = adc_values[0] / 4095.0 * 3;
    // PID[1] = adc_values[1] / 4095.0 * 3;
    // PID[2] = adc_values[2] / 4095.0 * 3;
    // speed = adc_values[3] / 4095.0 * 300 - 150;

    // PID_Set(&Motor_PID, PID);
    speed_pid_out = PID_Calc(&Motor_PID, cnt, speed);
    Set_Motor_PWM(speed_pid_out);
    // encoder_cnt ++;
    // if (encoder_cnt > 8) {
    //   encoder_cnt = 0;
    //   Get_CNT();
    // }
    
    vTaskDelay(task_freq);
  }
}