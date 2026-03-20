#ifndef __PID_H__
#define __PID_H__

typedef struct {
  float Kp;
  float Ki;
  float Kd;

  float set;
  float fdb;

  float maxout;
  float maxIout;

  float Pout;
  float Iout;
  float Dout;
  float out;

  float error[3];
} PID_t;

void PID_Init(PID_t *pid, const float PID[3], float maxout, float maxIout);
void PID_Set(PID_t *pid, const float PID[3]);
void PIC_Clear(PID_t *pid);
float PID_Calc(PID_t *pid, float fdb, float set);


#endif