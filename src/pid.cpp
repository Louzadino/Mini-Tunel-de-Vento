#include "pid.h"

#define INTEGRAL_SAIDA_MAX  60.0f
#define INTEGRAL_SAIDA_MIN  0.0f

void pid_inicializar(PID_Controlador *pid, float kp, float ki, float kd,
                     float setpoint, float min_out, float max_out) {
    pid->kp = kp;
    pid->ki = ki;
    pid->kd = kd;

    pid->setpoint = setpoint;
    pid->integral = 0.0f;
    pid->erro_anterior = 0.0f;

    pid->saida_min = min_out;
    pid->saida_max = max_out;
}

float pid_calcular(PID_Controlador *pid, float medida, float dt_segundos) {
    float erro = medida - pid->setpoint;

    /* 1. Proporcional */
    float P = pid->kp * erro;

    /* 2. Integral com Anti-Windup */
    pid->integral += erro * dt_segundos;
    float I = pid->ki * pid->integral;

    if (I > INTEGRAL_SAIDA_MAX) {
        I = INTEGRAL_SAIDA_MAX;
        if (pid->ki > 0.0f) pid->integral = I / pid->ki;
    } else if (I < INTEGRAL_SAIDA_MIN) {
        I = INTEGRAL_SAIDA_MIN;
        if (pid->ki > 0.0f) pid->integral = I / pid->ki;
    }

    /* 3. Derivativo */
    float derivada = (erro - pid->erro_anterior) / dt_segundos;
    float D = pid->kd * derivada;

    /* 4. Soma e saturacao final */
    float saida = P + I + D;

    if (saida > pid->saida_max) {
        saida = pid->saida_max;
    } else if (saida < pid->saida_min) {
        saida = pid->saida_min;
    }

    pid->erro_anterior = erro;

    return saida;
}