#ifndef LCD_I2C_H
#define LCD_I2C_H

#include "encoder.h"
#include <stdint.h>

void LCD_Config(void);
void LCD_Print(const char *str);
void altera_linha_coluna(uint8_t linha, uint8_t coluna);
void imprime_pid(float kp, float ki, float kd, ParametroPID sel, uint8_t editando);

#endif /* LCD_I2C_H */