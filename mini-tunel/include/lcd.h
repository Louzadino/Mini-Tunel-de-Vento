#ifndef LCD_H
#define LCD_H

#include <stdint.h>

void lcd_init(void);
void lcd_limpar(void);
void lcd_posicionar(uint8_t linha, uint8_t coluna);
void lcd_escrever_char(char c);
void lcd_escrever_texto(const char *str);
void imprime_pid(float kp, float ki, float kd, float erro,
                 uint8_t selecionado, uint8_t editando);

#endif /* LCD_H */