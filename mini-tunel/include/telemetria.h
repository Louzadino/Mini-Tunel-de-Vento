#ifndef TELEMETRIA_H
#define TELEMETRIA_H

#ifdef __cplusplus
extern "C" {
#endif

void telemetria_init(void);

void telemetria_enviar(float distancia, float erro,
                       float termo_P, float termo_I, float termo_D,
                       float Kp, float Ki, float Kd);

#ifdef __cplusplus
}
#endif

#endif /* TELEMETRIA_H */