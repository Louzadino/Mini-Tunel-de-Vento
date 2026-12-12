#ifndef ENCODER_H
#define ENCODER_H

#include <stdint.h>

typedef enum {
    PARAM_KP = 0,
    PARAM_KI = 1,
    PARAM_KD = 2
} ParametroPID;

void encoder_init(float kp_inicial, float ki_inicial, float kd_inicial);
uint8_t encoder_processar(void);
void ler_ganhos_seguros(float *kp, float *ki, float *kd);
ParametroPID encoder_obter_selecionado(void);
uint8_t encoder_esta_editando(void);

#endif /* ENCODER_H */