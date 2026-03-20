#include "Key_Task.h"
#include "FreeRTOS.h"
#include "task.h"

uint8_t key_state[4];
uint8_t last_key_state[4];

void Key_Task(void const *argument) {
  const TickType_t task_freq = 40;

  while(1) {
    last_key_state[0] = key_state[0];
    last_key_state[1] = key_state[1];
    last_key_state[2] = key_state[2];
    last_key_state[3] = key_state[3];

    key_state[0] = HAL_GPIO_ReadPin(K1_GPIO_Port, K1_Pin);
    key_state[1] = HAL_GPIO_ReadPin(K2_GPIO_Port, K2_Pin);
    key_state[2] = HAL_GPIO_ReadPin(K3_GPIO_Port, K3_Pin);
    key_state[3] = HAL_GPIO_ReadPin(K4_GPIO_Port, K4_Pin);

    vTaskDelay(task_freq);
  }
}