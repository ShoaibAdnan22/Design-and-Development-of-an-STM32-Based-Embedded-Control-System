#ifndef PID_H
#define PID_H
#include <stdbool.h>

typedef struct {
    float kp, ki, kd;       /* gains (output % per deg C) */
    float dt;               /* sample time [s] */
    float out_min, out_max; /* output limits [%] */
    float integral;         /* integrator state */
    float prev_meas;        /* previous measurement (derivative on measurement) */
    float d_filt;           /* low-pass filtered derivative */
    float alpha;            /* derivative filter coefficient 0..1 */
    bool  first;
} PID_Controller;

void  PID_Init(PID_Controller *p, float kp, float ki, float kd,
               float dt, float out_min, float out_max);
void  PID_Reset(PID_Controller *p);
float PID_Update(PID_Controller *p, float setpoint, float measurement);
#endif
