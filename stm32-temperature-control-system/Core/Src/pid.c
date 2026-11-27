#include "pid.h"

void PID_Init(PID_Controller *p, float kp, float ki, float kd,
              float dt, float out_min, float out_max)
{
    p->kp = kp; p->ki = ki; p->kd = kd; p->dt = dt;
    p->out_min = out_min; p->out_max = out_max;
    p->alpha = 0.8f;
    PID_Reset(p);
}

void PID_Reset(PID_Controller *p)
{
    p->integral = 0.0f; p->prev_meas = 0.0f; p->d_filt = 0.0f; p->first = true;
}

float PID_Update(PID_Controller *p, float sp, float meas)
{
    float err = sp - meas;

    if (p->first) { p->prev_meas = meas; p->first = false; }

    /* derivative on measurement (no kick on setpoint change) + low-pass filter */
    float d_raw = -(meas - p->prev_meas) / p->dt;
    p->d_filt = p->alpha * p->d_filt + (1.0f - p->alpha) * d_raw;
    p->prev_meas = meas;

    float i_cand = p->integral + p->ki * err * p->dt;
    float out = p->kp * err + i_cand + p->kd * p->d_filt;

    /* conditional integration = anti-windup */
    if (out > p->out_max) {
        out = p->out_max;
        if (err < 0.0f) p->integral = i_cand;
    } else if (out < p->out_min) {
        out = p->out_min;
        if (err > 0.0f) p->integral = i_cand;
    } else {
        p->integral = i_cand;
    }
    return out;
}
