#ifndef ENCODER_H
#define ENCODER_H

#include <stdint.h>

void encoder_init(float kp_inicial, float ki_inicial, float kd_inicial);
uint8_t encoder_processar(void);
void ler_ganhos_seguros(float *kp, float *ki, float *kd);
uint8_t encoder_obter_selecionado(void);
uint8_t encoder_esta_editando(void);

#endif /* ENCODER_H */