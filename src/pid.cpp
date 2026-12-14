#include "config.h"
#include "pid.h"

/* Limita a atuacao integral ao ajuste fino de +-10% */
#define INTEGRAL_SAIDA_MAX      10.0f
#define INTEGRAL_SAIDA_MIN     -10.0f
#define ZONA_INTEGRACAO_CM      6.0f

/* Suaviza variacoes de milimetros no calculo derivativo */
#define DERIVADA_FILTRO_ALFA    0.35f

void pid_inicializar(PID_Controlador *pid, float kp, float ki, float kd,
                     float setpoint, float min_out, float max_out) {
    pid->kp = kp;
    pid->ki = ki;
    pid->kd = kd;

    pid->pwm_base = PID_PWM_BASE;
    pid->setpoint = setpoint;
    pid->integral = 0.0f;
    pid->medida_anterior = setpoint;
    pid->derivada_filtrada = 0.0f;
    pid->primeira_execucao = 1;

    pid->saida_min = min_out;
    pid->saida_max = max_out;
}

float pid_calcular(PID_Controlador *pid, float medida, float dt_segundos) {
    if (pid->primeira_execucao) {
        pid->medida_anterior = medida;
        pid->primeira_execucao = 0;
    }

    float erro = medida - pid->setpoint;

    /* 1. Proporcional */
    float P = pid->kp * erro;

    /* 2. Integral condicional (acumula apenas perto do centro do tunel) */
    if (erro > -ZONA_INTEGRACAO_CM && erro < ZONA_INTEGRACAO_CM) {
        pid->integral += erro * dt_segundos;
    }

    float I = pid->ki * pid->integral;

    if (I > INTEGRAL_SAIDA_MAX) {
        I = INTEGRAL_SAIDA_MAX;
        if (pid->ki > 0.0f) pid->integral = I / pid->ki;
    } else if (I < INTEGRAL_SAIDA_MIN) {
        I = INTEGRAL_SAIDA_MIN;
        if (pid->ki > 0.0f) pid->integral = I / pid->ki;
    }

    /* 3. Derivativo filtrado na medida (atua como freio aerodinamico) */
    float derivada_bruta = (medida - pid->medida_anterior) / dt_segundos;
    pid->derivada_filtrada = (DERIVADA_FILTRO_ALFA * derivada_bruta) +
                             ((1.0f - DERIVADA_FILTRO_ALFA) * pid->derivada_filtrada);
    float D = pid->kd * pid->derivada_filtrada;

    /* 4. Soma com feedforward de base e saturacao */
    float saida = pid->pwm_base + P + I + D;

    if (saida > pid->saida_max) {
        saida = pid->saida_max;
    } else if (saida < pid->saida_min) {
        saida = pid->saida_min;
    }

    pid->medida_anterior = medida;

    return saida;
}