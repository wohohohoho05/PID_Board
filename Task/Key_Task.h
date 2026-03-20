#ifndef __KEY_TASK_H__
#define __KEY_TASK_H__

#include "main.h"

extern uint8_t key_state[4];
extern uint8_t last_key_state[4];

void Key_Task(void const *argument);

#endif