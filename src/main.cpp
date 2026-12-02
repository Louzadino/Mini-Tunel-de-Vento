#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#include <stdlib.h>

/* Mapeamento dos pinos no PORTB do ATmega328P (Arduino Uno) */
#define PINO_TRIG  PB0   /* Pino Digital 8  -> TRIG */
#define PINO_ECHO  PB2   /* Pino Digital 10 -> ECHO */

/* --- Configuracao da comunicacao Serial (UART a 9600 bps) --- */
void uart_init(void) {
    /* Para 16 MHz e 9600 baud: UBRR0 = (16000000 / (16 * 9600)) - 1 = 103 */
    uint16_t ubrr = 103;
    UBRR0H = (uint8_t)(ubrr >> 8);
    UBRR0L = (uint8_t)ubrr;

    UCSR0B = (1 << TXEN0);                          /* Habilita transmissao (TX) */
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);         /* Formato: 8 bits, sem paridade, 1 stop bit */
}

void uart_enviar_texto(const char *texto) {
    while (*texto) {
        while (!(UCSR0A & (1 << UDRE0)));           /* Espera o buffer de envio esvaziar */
        UDR0 = *texto++;
    }
}

void uart_enviar_numero(uint16_t numero) {
    char buffer[8];
    utoa(numero, buffer, 10);                       /* Converte inteiro sem sinal para texto */
    uart_enviar_texto(buffer);
}

/* --- Configuracao do Sensor Ultrassonico HC-SR04 --- */
void sensor_init(void) {
    DDRB |= (1 << PINO_TRIG);       /* TRIG como SAIDA (1) */
    DDRB &= ~(1 << PINO_ECHO);      /* ECHO como ENTRADA (0) */
    PORTB &= ~(1 << PINO_TRIG);     /* Garante TRIG iniciando em nivel baixo */

    /* Configura Timer1 como cronometro livre com prescaler = 8:
     * A 16 MHz, cada incremento de TCNT1 equivale exatamente a 0,5 us.
     */
    TCCR1A = 0;
    TCCR1B = (1 << CS11);
}

/* Retorna a distancia em centimetros (ou 0 se estiver fora de alcance / desconectado) */
uint16_t sensor_ler_cm(void) {
    /* 1. Envia pulso de disparo de 10 us no pino TRIG */
    PORTB |= (1 << PINO_TRIG);
    _delay_us(10);
    PORTB &= ~(1 << PINO_TRIG);

    /* 2. Aguarda o pino ECHO subir para nivel alto (timeout de ~30 ms) */
    TCNT1 = 0;
    while (!(PINB & (1 << PINO_ECHO))) {
        if (TCNT1 > 60000U) {
            return 0;
        }
    }

    /* 3. Zera o cronometro e mede quanto tempo o ECHO fica em nivel alto */
    TCNT1 = 0;
    while (PINB & (1 << PINO_ECHO)) {
        if (TCNT1 > 60000U) {
            return 0;
        }
    }

    uint16_t ticks = TCNT1;

    /* Como 1 tick = 0,5 us e distancia_cm = tempo_us / 58:
     * distancia_cm = (ticks / 2) / 58 = ticks / 116
     */
    return ticks / 116U;
}

int main(void) {
    uart_init();
    sensor_init();

    uart_enviar_texto("Iniciando teste do HC-SR04...\r\n");

    while (1) {
        uint16_t distancia = sensor_ler_cm();

        if (distancia == 0) {
            uart_enviar_texto("Fora de alcance ou erro de leitura\r\n");
        } else {
            uart_enviar_texto("Distancia: ");
            uart_enviar_numero(distancia);
            uart_enviar_texto(" cm\r\n");
        }

        _delay_ms(200);
    }

    return 0;
}