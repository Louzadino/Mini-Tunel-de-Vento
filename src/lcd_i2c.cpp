#include "config.h"
#include "i2c.h"
#include "lcd_i2c.h"
#include <util/delay.h>
#include <stdlib.h>
#include <stdio.h>

#define RS_I                0
#define RS_D                1
#define LCD_INIT_CMD        0x30
#define CLEAR_DISPLAY       0x01
#define DISPLAY_CTRL_ON     0x0C
#define FUNCTION_SET_4      0x2C    /* 4 bits, 2 linhas */

#define DISPLAY_I2C_ADDR    0x27
#define PCF_RS              (1 << 0)
#define PCF_RW              (1 << 1)
#define PCF_E               (1 << 2)
#define PCF_BL              (1 << 3)

static void LCD_i2c(uint8_t data) {
    write_i2c(data | PCF_BL);
    _delay_us(1);
    write_i2c(data | PCF_E | PCF_BL);
    _delay_us(1);
    write_i2c(data | PCF_BL);
    _delay_us(50);
}

static void LCD_Write(uint8_t data, uint8_t D_I) {
    start_i2c();
    write_i2c((uint8_t)(DISPLAY_I2C_ADDR << 1));

    /* Envia nibble alto */
    uint8_t high = data & 0xF0;
    LCD_i2c(high | D_I);

    /* Envia nibble baixo */
    uint8_t low = (uint8_t)((data << 4) & 0xF0);
    LCD_i2c(low | D_I);

    stop_i2c();
}

void LCD_Config(void) {
    _delay_ms(50);

    /* Sequencia de inicializacao para modo 4 bits */
    start_i2c();
    write_i2c((uint8_t)(DISPLAY_I2C_ADDR << 1));
    LCD_i2c(LCD_INIT_CMD);
    _delay_ms(5);
    LCD_i2c(LCD_INIT_CMD);
    _delay_us(150);
    LCD_i2c(LCD_INIT_CMD);
    _delay_us(150);
    LCD_i2c(0x20);  /* Habilita modo 4-bit */
    stop_i2c();

    LCD_Write(FUNCTION_SET_4, RS_I);
    LCD_Write(CLEAR_DISPLAY, RS_I);
    _delay_ms(2);
    LCD_Write(DISPLAY_CTRL_ON, RS_I);
    LCD_Write(0x06, RS_I);  /* Cursor incrementa sem shift */
}

void LCD_Print(const char *str) {
    while (*str) {
        LCD_Write((uint8_t)(*str++), RS_D);
    }
}

void altera_linha_coluna(uint8_t linha, uint8_t coluna) {
    uint8_t cmd = (linha == 0U) ? (uint8_t)(0x80 + coluna) : (uint8_t)(0xC0 + coluna);
    LCD_Write(cmd, RS_I);
}

void imprime_pid(float kp, float ki, float kd, ParametroPID sel, uint8_t editando) {
    char linha0[17];
    char linha1[17];
    char s_kp[8], s_ki[8], s_kd[8];

    dtostrf(kp, 4, 2, s_kp);
    dtostrf(ki, 4, 2, s_ki);
    dtostrf(kd, 4, 2, s_kd);

    char m_kp = ' ';
    char m_ki = ' ';
    char m_kd = ' ';

    if (sel == PARAM_KP) {
        m_kp = editando ? '#' : '>';
    } else if (sel == PARAM_KI) {
        m_ki = editando ? '#' : '>';
    } else if (sel == PARAM_KD) {
        m_kd = editando ? '#' : '>';
    }

    /* Linha 0: Kp e Ki (ate 16 chars) */
    snprintf(linha0, sizeof(linha0), "%cP:%s %cI:%s", m_kp, s_kp, m_ki, s_ki);
    /* Linha 1: Kd e indicador de modo */
    snprintf(linha1, sizeof(linha1), "%cD:%s  [%s]  ", m_kd, s_kd, editando ? "EDIT" : "SEL ");

    altera_linha_coluna(0, 0);
    LCD_Print(linha0);

    altera_linha_coluna(1, 0);
    LCD_Print(linha1);
}