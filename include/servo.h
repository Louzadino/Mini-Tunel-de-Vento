#ifndef SERVO_H
#define SERVO_H

#include <stdint.h>

typedef enum {
    SERVO_PARADO = 0,
    SERVO_ESQUERDA,
    SERVO_DIREITA
} Servo_Direcao;

void servo_init(void);
void servo_mover(Servo_Direcao direcao);
void servo_definir_pulso_us(uint16_t pulso_us);

#endif /* SERVO_H */