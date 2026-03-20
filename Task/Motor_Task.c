#include "Motor_Task.h"
#include "FreeRTOS.h"
#include "task.h"

#include "bsp_motor.h"
#include "Key_Task.h"

#define SPEED_DIFF 5
#define CLIP(x, xmin, xmax) ((x)>(xmax)?(xmax):((x)<(xmin)?(xmin):(x)))

int8_t speed = 0;
uint8_t encoder_cnt = 0;

void Motor_Task(void const *argument) {
  const TickType_t task_freq = 5;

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
    Set_Motor_PWM(speed);

    encoder_cnt ++;
    if (encoder_cnt > 8) {
      encoder_cnt = 0;
      Get_CNT();
    }
    
    vTaskDelay(task_freq);
  }
}