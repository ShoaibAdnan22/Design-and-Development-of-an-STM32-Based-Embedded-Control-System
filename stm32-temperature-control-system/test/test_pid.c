/* Host-side (PC) unit tests + closed-loop simulation of the PID against a
 * first-order thermal plant.
 * Build: gcc -O2 -Wall -I../Core/Inc test_pid.c ../Core/Src/pid.c -o test_pid -lm */
#include <stdio.h>
#include <math.h>
#include <assert.h>
#include "pid.h"

static unsigned lcg = 12345u;
static float noise(void) { lcg = lcg * 1664525u + 1013904223u; return ((lcg >> 16) / 65535.0f - 0.5f) * 0.3f; }

static void unit_tests(void)
{
    PID_Controller p;
    PID_Init(&p, 4.0f, 0.15f, 10.0f, 0.1f, 0.0f, 100.0f);
    assert(PID_Update(&p, 100.0f, 20.0f) == 100.0f);      /* output clamps high */
    PID_Init(&p, 4.0f, 0.15f, 10.0f, 0.1f, 0.0f, 100.0f);
    assert(PID_Update(&p, 20.0f, 60.0f) == 0.0f);         /* output clamps low  */
    PID_Init(&p, 4.0f, 0.15f, 10.0f, 0.1f, 0.0f, 100.0f);
    for (int i = 0; i < 1000; i++) PID_Update(&p, 100.0f, 20.0f);
    assert(p.integral < 100.0f);                          /* anti-windup works  */
    PID_Init(&p, 4.0f, 0.15f, 10.0f, 0.1f, 0.0f, 100.0f);
    assert(fabsf(PID_Update(&p, 30.0f, 30.0f)) < 1e-6f);  /* zero error -> zero */
    puts("unit tests: 4/4 PASS");
}

int main(void)
{
    unit_tests();
    const float dt = 0.1f, K = 60.0f, tau = 40.0f;        /* plant: 60 C rise @100%, tau 40 s */
    float T = 25.0f, amb = 25.0f, sp = 45.0f;
    PID_Controller p;
    PID_Init(&p, 4.0f, 0.15f, 10.0f, dt, 0.0f, 100.0f);
    FILE *f = fopen("../results/simulation.csv", "w");
    fprintf(f, "t_s,setpoint_C,temp_C,duty_pct\n");
    for (int k = 0; k <= 6000; k++) {
        float t = k * dt;
        if (t >= 300.0f) amb = 20.0f;                     /* disturbance: ambient drops 5 C */
        if (t >= 450.0f) sp = 55.0f;                      /* setpoint step 45 -> 55 C       */
        float meas = T + noise();
        meas = roundf(meas / 0.0806f) * 0.0806f;          /* 12-bit ADC + LM35 quantisation */
        float u = PID_Update(&p, sp, meas);
        T += dt * ((amb - T) + K * u / 100.0f) / tau;
        if (k % 5 == 0) fprintf(f, "%.1f,%.1f,%.3f,%.2f\n", t, sp, T, u);
    }
    fclose(f);
    return 0;
}
