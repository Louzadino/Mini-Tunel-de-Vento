#include "config.h"
#include "lcd.h"
#include <avr/io.h>
#include <util/delay.h>

static void lcd_pulso_enable(void) {
    LCD_E_PORT |= (1 << LCD_E_PIN);
    _delay_us(1);
    LCD_E_PORT &= ~(1 << LCD_E_PIN);
    _delay_us(50);
}

static void lcd_enviar_nibble(uint8_t nibble) {
    if (nibble & 0x01) LCD_D4_PORT |= (1 << LCD_D4_PIN);
    else               LCD_D4_PORT &= ~(1 << LCD_D4_PIN);

    if (nibble & 0x02) LCD_D5_PORT |= (1 << LCD_D5_PIN);
    else               LCD_D5_PORT &= ~(1 << LCD_D5_PIN);

    if (nibble & 0x04) LCD_D6_PORT |= (1 << LCD_D6_PIN);
    else               LCD_D6_PORT &= ~(1 << LCD_D6_PIN);

    if (nibble & 0x08) LCD_D7_PORT |= (1 << LCD_D7_PIN);
    else               LCD_D7_PORT &= ~(1 << LCD_D7_PIN);

    lcd_pulso_enable();
}

static void lcd_enviar_byte(uint8_t valor, uint8_t modo_dado) {
    if (modo_dado) {
        LCD_RS_PORT |= (1 << LCD_RS_PIN);
    } else {
        LCD_RS_PORT &= ~(1 << LCD_RS_PIN);
    }

    lcd_enviar_nibble(valor >> 4);
    lcd_enviar_nibble(valor & 0x0F);
}

static void lcd_comando(uint8_t cmd) {
    lcd_enviar_byte(cmd, 0);
}

void lcd_init(void) {
    /* Garante o modulo TWI/I2C desligado para liberar PC5 (A5) como saida digital */
    TWCR &= ~(1 << TWEN);

    LCD_RS_DDR |= (1 << LCD_RS_PIN);
    LCD_E_DDR  |= (1 << LCD_E_PIN);
    LCD_D4_DDR |= (1 << LCD_D4_PIN);
    LCD_D5_DDR |= (1 << LCD_D5_PIN);
    LCD_D6_DDR |= (1 << LCD_D6_PIN);
    LCD_D7_DDR |= (1 << LCD_D7_PIN);

    LCD_RS_PORT &= ~(1 << LCD_RS_PIN);
    LCD_E_PORT  &= ~(1 << LCD_E_PIN);

    /* Sequencia oficial de inicializacao HD44780 em 4 bits */
    _delay_ms(50);
    lcd_enviar_nibble(0x03);
    _delay_ms(5);
    lcd_enviar_nibble(0x03);
    _delay_us(150);
    lcd_enviar_nibble(0x03);
    _delay_us(150);
    lcd_enviar_nibble(0x02);
    _delay_us(150);

    lcd_comando(0x28);  /* 4 bits, 2 linhas, matriz 5x8 */
    lcd_comando(0x0C);  /* Display ligado, cursor desligado */
    lcd_comando(0x06);  /* Incremento automatico para a direita */
    lcd_limpar();
}

void lcd_limpar(void) {
    lcd_comando(0x01);
    _delay_ms(2);
}

void lcd_posicionar(uint8_t linha, uint8_t coluna) {
    uint8_t base = (linha == 0) ? 0x80 : 0xC0;
    lcd_comando(base + (coluna & 0x0F));
}

void lcd_escrever_char(char c) {
    lcd_enviar_byte((uint8_t)c, 1);
}

void lcd_escrever_texto(const char *str) {
    while (*str) {
        lcd_escrever_char(*str++);
    }
}

static void lcd_escrever_2dec(float valor) {
    if (valor < 0.0f) {
        lcd_escrever_char('-');
        valor = -valor;
    }
    uint16_t centesimos = (uint16_t)(valor * 100.0f + 0.5f);
    uint16_t inteiro = centesimos / 100U;
    uint8_t frac = (uint8_t)(centesimos % 100U);

    if (inteiro >= 10U) {
        lcd_escrever_char('0' + (char)((inteiro / 10U) % 10U));
    }
    lcd_escrever_char('0' + (char)(inteiro % 10U));
    lcd_escrever_char('.');
    lcd_escrever_char('0' + (char)(frac / 10U));
    lcd_escrever_char('0' + (char)(frac % 10U));
}

static void lcd_escrever_erro_1dec(float erro) {
    if (erro >= 0.0f) {
        lcd_escrever_char('+');
    } else {
        lcd_escrever_char('-');
        erro = -erro;
    }
    uint16_t decimos = (uint16_t)(erro * 10.0f + 0.5f);
    uint16_t inteiro = decimos / 10U;
    uint8_t frac = (uint8_t)(decimos % 10U);

    lcd_escrever_char('0' + (char)((inteiro / 10U) % 10U));
    lcd_escrever_char('0' + (char)(inteiro % 10U));
    lcd_escrever_char('.');
    lcd_escrever_char('0' + (char)frac);
}

void imprime_pid(float kp, float ki, float kd, float erro,
                 uint8_t selecionado, uint8_t editando) {
    char marca = editando ? '*' : '>';

    /* Linha 0: P:2.20  I:0.45 */
    lcd_posicionar(0, 0);
    lcd_escrever_char((selecionado == 0) ? marca : ' ');
    lcd_escrever_texto("P:");
    lcd_escrever_2dec(kp);
    lcd_escrever_texto("  ");
    lcd_escrever_char((selecionado == 1) ? marca : ' ');
    lcd_escrever_texto("I:");
    lcd_escrever_2dec(ki);
    lcd_escrever_texto("  ");

    /* Linha 1: D:1.10 E:+00.0 */
    lcd_posicionar(1, 0);
    lcd_escrever_char((selecionado == 2) ? marca : ' ');
    lcd_escrever_texto("D:");
    lcd_escrever_2dec(kd);
    lcd_escrever_texto(" E:");
    lcd_escrever_erro_1dec(erro);
    lcd_escrever_char(' ');
}