#include "pid.h"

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
    /* 1. Erro positivo quando objeto esta mais longe que o setpoint */
    float erro = medida - pid->setpoint;

    /* 2. Termo Proporcional */
    float P = pid->kp * erro;

    /* 3. Termo Integral com Anti-Windup */
    pid->integral += erro * dt_segundos;
    float I = pid->ki * pid->integral;

    if (I > pid->saida_max) {
        I = pid->saida_max;
        if (pid->ki > 0.0f) {
            pid->integral = I / pid->ki;
        }
    } else if (I < pid->saida_min) {
        I = pid->saida_min;
        if (pid->ki > 0.0f) {
            pid->integral = I / pid->ki;
        }
    }

    /* 4. Termo Derivativo */
    float derivada = (erro - pid->erro_anterior) / dt_segundos;
    float D = pid->kd * derivada;

    /* 5. Soma total e saturacao nos limites de PWM (0% a 100%) */
    float saida = P + I + D;

    if (saida > pid->saida_max) {
        saida = pid->saida_max;
    } else if (saida < pid->saida_min) {
        saida = pid->saida_min;
    }

    /* Atualiza memoria do erro para a proxima iteracao */
    pid->erro_anterior = erro;

    return saida;
}