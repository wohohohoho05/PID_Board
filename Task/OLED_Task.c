#include "OLED_Task.h"
#include "FreeRTOS.h"
#include "task.h"

#include "bsp_oled.h"
#include "bsp_adc.h"
#include "bsp_motor.h"
#include "Key_Task.h"
#include "Motor_Task.h"

void OLED_Task(void const *argument) {
  const TickType_t task_freq = 5;
  OLED_Init();

  while(1) {
    OLED_Clear();
    // OLED_Printf(0, 0, OLED_8X16, "RP1: %d", adc_values[0]);
    // OLED_Printf(0, 16, OLED_8X16, "RP2: %d", adc_values[1]);
    // OLED_Printf(0, 32, OLED_8X16, "RP3: %d", adc_values[2]);
    // OLED_Printf(0, 48, OLED_8X16, "RP4: %d", adc_values[3]);

    // OLED_Printf(0, 0, OLED_8X16, "K1: %d", key_state[0]);
    // OLED_Printf(0, 16, OLED_8X16, "K2: %d", key_state[1]);
    // OLED_Printf(0, 32, OLED_8X16, "K3: %d", key_state[2]);
    // OLED_Printf(0, 48, OLED_8X16, "K4: %d", key_state[3]);

    // OLED_Printf(0, 0, OLED_8X16, "SPEED: %d", speed);
    // OLED_Printf(0, 16, OLED_8X16, "CNT: %d", cnt);
    // OLED_Printf(0, 32, OLED_8X16, "POSITION: %d", pos);

    OLED_Printf(0, 0, OLED_8X16, "Kp:%4.2f", Motor_PID.Kp);
    OLED_Printf(0, 16, OLED_8X16, "Ki:%4.2f", Motor_PID.Ki);
    OLED_Printf(0, 32, OLED_8X16, "Kd:%4.2f", Motor_PID.Kd);
    OLED_Printf(64, 0, OLED_8X16, "Tg:%4.2f", speed);
    OLED_Printf(64, 16, OLED_8X16, "Fb:%4d", cnt);
    OLED_Printf(64, 32, OLED_8X16, "out:%4.2f", Motor_PID.out);

    OLED_Update();

    vTaskDelay(task_freq);
  }

}