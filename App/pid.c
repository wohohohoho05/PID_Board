#include "pid.h"

void PID_Init(PID_t *pid, const float PID[3], float maxout, float maxIout) {
  pid->Kp = PID[0];
  pid->Ki = PID[1];
  pid->Kd = PID[2];

  pid->maxout = maxout;
  pid->maxIout = maxIout;

  pid->error[0] = pid->error[1] = pid->error[2] = pid->Pout = pid->Iout = pid->Dout = pid->out = 0.0f;
}

void PID_Set(PID_t *pid, const float PID[3]) {
  pid->Kp = PID[0];
  pid->Ki = PID[1];
  pid->Kd = PID[2];
}

void PID_Clear(PID_t *pid) {
  pid->error[0] = pid->error[1] = pid->error[2] = pid->Pout = pid->Iout = pid->Dout = pid->out = 0.0f;
}

float PID_Calc(PID_t *pid, float fdb, float set) {
  pid->error[2] = pid->error[1];
  pid->error[1] = pid->error[0];
  pid->error[0] = set - fdb;
  pid->set = set;
  float last_fdb = pid->fdb;
  pid->fdb = fdb;

  pid->Pout = pid->Kp * pid->error[0];
  pid->Iout += pid->Ki * pid->error[0];
  pid->Dout = pid->Kd * (pid->error[0] - pid->error[1]);

  if (pid->Iout > pid->maxIout) pid->Iout = pid->maxIout;
  if (pid->Iout < -(pid->maxIout)) pid->Iout = -(pid->maxIout);
  pid->out = pid->Pout + pid->Iout + pid->Dout;
  if (pid->out > pid->maxout) pid->out = pid->maxout;
  if (pid->out < -(pid->maxout)) pid->out = -(pid->maxout);

  return pid->out;
}