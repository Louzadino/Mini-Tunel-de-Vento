#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>
#include <util/delay.h>
#include <util/atomic.h>
#include <stdint.h>
#include <stdlib.h>

/* =========================================================================
 * Configuracao de Hardware e Calibracao
 * ========================================================================= */
#define SERVO_DDR               DDRB
#define SERVO_PIN               PB1     /* Pino Digital 9 (OC1A - Timer1) */

/* Opcional: Chave fim de curso no Pino Digital 7 (PD7) ligada ao GND na horizontal */
#define USAR_CHAVE_HOME         0       /* Mude para 1 quando instalar a chave */
#define HOME_DDR                DDRD
#define HOME_PORT               PORTD
#define HOME_PIN_REG            PIND
#define HOME_PIN                PD7     /* Pino Digital 7 */

/* Pulsos PWM do SM-S4303R (em microssegundos) */
#define PULSO_NEUTRO_US         1500U   /* Parado (ajuste o trimpot se deslizar) */
#define VELOCIDADE_TESTE_PCT    50      /* 50% evita trancos e facilita parar no angulo */

/* CALIBRACAO: Tempo em ms para girar 1 grau na velocidade acima (a ~5.9V).
 * Teste enviando '360' no Monitor Serial:
 * - Se girar MENOS que 1 volta completa, AUMENTE este valor.
 * - Se girar MAIS que 1 volta completa, DIMINUA este valor.
 */
#define MS_POR_GRAU             6.8f

static int16_t angulo_atual = 0;

/* =========================================================================
 * UART (115200 bps) para enviar comandos de angulo pelo Monitor Serial
 * ========================================================================= */
void uart_init(void) {
    UCSR0A = (1 << U2X0);
    UBRR0H = 0;
    UBRR0L = 16;
    UCSR0B = (1 << RXEN0) | (1 << TXEN0);   /* Habilita RX (leitura) e TX (escrita) */
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void uart_enviar_texto(const char *texto) {
    while (*texto) {
        while (!(UCSR0A & (1 << UDRE0)));
        UDR0 = *texto++;
    }
}

void uart_enviar_int(int16_t valor) {
    char buf[10];
    itoa(valor, buf, 10);
    uart_enviar_texto(buf);
}

/* Le uma linha terminada em Enter (\n ou \r) do Monitor Serial */
void uart_ler_linha(char *buffer, uint8_t tamanho_max) {
    uint8_t i = 0;
    while (1) {
        while (!(UCSR0A & (1 << RXC0)));    /* Aguarda chegar um caractere */
        char c = UDR0;

        if (c == '\r' || c == '\n') {
            if (i > 0) {
                buffer[i] = '\0';
                return;
            }
        } else if (i < (tamanho_max - 1)) {
            buffer[i++] = c;
        }
    }
}

/* =========================================================================
 * Driver Timer1 (50 Hz) e Controle do SM-S4303R
 * ========================================================================= */
void servo_init(void) {
    SERVO_DDR |= (1 << SERVO_PIN);

    /* Fast PWM Modo 14 (TOP = ICR1), Prescaler = 8 (1 tick = 0,5 us) */
    ICR1  = 39999U;                         /* Periodo exato de 20 ms (50 Hz) */
    OCR1A = PULSO_NEUTRO_US * 2U;           /* Inicia parado em 1500 us */

    TCCR1A = (1 << COM1A1) | (1 << WGM11);
    TCCR1B = (1 << WGM13) | (1 << WGM12) | (1 << CS11);
}

void servo_parar(void) {
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        OCR1A = PULSO_NEUTRO_US * 2U;
    }
}

/* Define velocidade de -100% (1000 us) a +100% (2000 us) */
void servo_velocidade(int8_t pct) {
    if (pct > 100) pct = 100;
    if (pct < -100) pct = -100;

    if (pct == 0) {
        servo_parar();
        return;
    }

    uint16_t pulso_us = (uint16_t)((int16_t)PULSO_NEUTRO_US + ((int16_t)pct * 5));
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        OCR1A = pulso_us * 2U;
    }
}

/* Busca automaticamente a posicao horizontal usando uma chave fim de curso no D7 */
void servo_buscar_home(void) {
#if USAR_CHAVE_HOME
    HOME_DDR &= ~(1 << HOME_PIN);           /* PD7 como entrada */
    HOME_PORT |= (1 << HOME_PIN);           /* Ativa resistor pull-up interno */

    uart_enviar_texto("Buscando posicao horizontal (HOME)...\r\n");

    /* Gira lentamente ate a chave fechar contato com GND (nivel 0) */
    if (HOME_PIN_REG & (1 << HOME_PIN)) {
        servo_velocidade(25);
        while (HOME_PIN_REG & (1 << HOME_PIN)) {
            /* Aguarda acionar a chave */
        }
    }
    servo_parar();
    angulo_atual = 0;
    uart_enviar_texto("Posicao inicial (0 graus) alinhada!\r\n");
#else
    servo_parar();
    angulo_atual = 0;
#endif
}

/* Move a rampa para um angulo absoluto em relacao a horizontal (0 graus) */
void servo_ir_para_angulo(int16_t angulo_alvo) {
    int16_t delta = angulo_alvo - angulo_atual;

    if (delta == 0) {
        servo_parar();
        return;
    }

    int8_t sentido = (delta > 0) ? VELOCIDADE_TESTE_PCT : -VELOCIDADE_TESTE_PCT;
    uint16_t graus_abs = (uint16_t)((delta > 0) ? delta : -delta);
    uint32_t tempo_ms = (uint32_t)((float)graus_abs * MS_POR_GRAU);

    servo_velocidade(sentido);

    while (tempo_ms > 0) {
        _delay_ms(1);
        tempo_ms--;
    }

    servo_parar();
    angulo_atual = angulo_alvo;
}

/* =========================================================================
 * Programa Principal
 * ========================================================================= */
int main(void) {
    char entrada[16];

    uart_init();
    servo_init();

    /* Garante a posicao inicial logo ao energizar/resetar */
    servo_buscar_home();

    uart_enviar_texto("\r\n=== Teste de Angulos do Servo (Posicao Inicial = 0) ===\r\n");
    uart_enviar_texto("Digite o angulo desejado e aperte Enter (ex: 45, 90, 180, 0, 360):\r\n");

    while (1) {
        uart_enviar_texto("\r\nAngulo atual: ");
        uart_enviar_int(angulo_atual);
        uart_enviar_texto(" graus -> Novo alvo: ");

        uart_ler_linha(entrada, sizeof(entrada));
        int16_t alvo = (int16_t)atoi(entrada);

        uart_enviar_int(alvo);
        uart_enviar_texto(" graus...\r\n");

        servo_ir_para_angulo(alvo);
    }

    return 0;
}