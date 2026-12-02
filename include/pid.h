#ifndef PID_H
#define PID_H

typedef struct {
    float kp;
    float ki;
    float kd;

    float setpoint;
    float integral;
    float erro_anterior;

    float saida_min;
    float saida_max;
} PID_Controlador;

void pid_inicializar(PID_Controlador *pid, float kp, float ki, float kd,
                     float setpoint, float min_out, float max_out);

float pid_calcular(PID_Controlador *pid, float medida, float dt_segundos);

#endif /* PID_H */