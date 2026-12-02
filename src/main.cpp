#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>

/* Mapeamento dos pinos no PORTD do ATmega328P (Arduino Uno) */
#define PINO_IN1  PD2   /* Pino Digital 2 -> L298N IN1 */
#define PINO_IN2  PD4   /* Pino Digital 4 -> L298N IN2 */
#define PINO_ENA  PD6   /* Pino Digital 6 -> L298N ENA (PWM Timer0) */

void configurar_ventoinha(void) {
    /* 1. Define os pinos 2, 4 e 6 como SAIDA */
    DDRD |= (1 << PINO_IN1) | (1 << PINO_IN2) | (1 << PINO_ENA);

    /* 2. Garante que a ponte H comece desligada */
    PORTD &= ~((1 << PINO_IN1) | (1 << PINO_IN2) | (1 << PINO_ENA));

    /* 3. Configura o Timer0 para PWM no pino 6 (OC0A) a ~3,92 kHz */
    OCR0A  = 0;
    TCCR0A = (1 << COM0A1) | (1 << WGM00);
    TCCR0B = (1 << CS01);
}

void parar_ventoinha(void) {
    OCR0A = 0;
    PORTD &= ~((1 << PINO_IN1) | (1 << PINO_IN2));
}

void definir_velocidade(uint8_t porcentagem) {
    if (porcentagem > 100) {
        porcentagem = 100;
    }

    if (porcentagem == 0) {
        parar_ventoinha();
        return;
    }

    /* Fixa o sentido unico seguro: IN1 = 1 e IN2 = 0 */
    PORTD |= (1 << PINO_IN1);
    PORTD &= ~(1 << PINO_IN2);

    /* Converte 0..100% para 0..255 */
    OCR0A = (uint8_t)(((uint16_t)porcentagem * 255U) / 100U);
}

int main(void) {
    configurar_ventoinha();

    while (1) {
        /* 1. Parada por 2 segundos */
        parar_ventoinha();
        _delay_ms(2000);

        /* 2. Pulso inicial em 100% por 800 ms para vencer a inercia */
        definir_velocidade(100);
        _delay_ms(800);

        /* 3. Degraus de velocidade (3 segundos cada) */
        definir_velocidade(40);
        _delay_ms(3000);

        definir_velocidade(70);
        _delay_ms(3000);

        definir_velocidade(100);
        _delay_ms(3000);
    }

    return 0;
}