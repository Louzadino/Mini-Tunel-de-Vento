#ifndef FAN_H
#define FAN_H

#include <stdint.h>

void fan_init(void);
void fan_parar(void);
void fan_definir_velocidade(uint8_t porcentagem);

#endif /* FAN_H */