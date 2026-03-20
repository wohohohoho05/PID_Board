#include "LED_Task.h"
#include "FreeRTOS.h"
#include "task.h"

void LED_Task(void const *argument) {
  const TickType_t task_freq = 500;
  
  while(1) {
    HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
    vTaskDelay(task_freq);
  }
  
}