#ifndef PID_H
#define PID_H

#include <stdint.h>

typedef struct {
    float kp;
    float ki;
    float kd;

    float pwm_base;
    float setpoint;
    float integral;
    float medida_anterior;
    float derivada_filtrada;
    uint8_t primeira_execucao;

    float saida_min;
    float saida_max;
} PID_Controlador;

void pid_inicializar(PID_Controlador *pid, float kp, float ki, float kd,
                     float setpoint, float min_out, float max_out);

float pid_calcular(PID_Controlador *pid, float medida, float dt_segundos);

float pid_get_termo_P(void);
float pid_get_termo_I(void);
float pid_get_termo_D(void);

#endif /* PID_H */