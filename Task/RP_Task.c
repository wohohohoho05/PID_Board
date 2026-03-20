#include "RP_Task.h"
#include "FreeRTOS.h"
#include "task.h"

#include "bsp_adc.h"

void RP_Task(void const *argument) {
  const TickType_t task_freq = 5;

  while(1) {
    Read_All_Pots();
    vTaskDelay(task_freq);
  }
}