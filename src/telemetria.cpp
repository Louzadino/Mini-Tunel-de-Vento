#include "config.h"
#include "telemetria.h"
#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>

#define UBRR_VAL ((F_CPU / (16UL * TELEMETRIA_BAUD)) - 1UL)

/* Ring buffer de 256 bytes para envio assincrono sem travar o loop PID */
#define TX_BUF_SIZE 256U
#define TX_BUF_MASK (TX_BUF_SIZE - 1U)

static volatile uint8_t tx_buf[TX_BUF_SIZE];
static volatile uint8_t tx_head = 0;
static volatile uint8_t tx_tail = 0;

ISR(USART_UDRE_vect) {
    if (tx_head != tx_tail) {
        UDR0 = tx_buf[tx_tail];
        tx_tail = (tx_tail + 1U) & TX_BUF_MASK;
    } else {
        UCSR0B &= ~(1 << UDRIE0);
    }
}

void telemetria_init(void) {
    UBRR0H = (uint8_t)(UBRR_VAL >> 8);
    UBRR0L = (uint8_t)(UBRR_VAL & 0xFF);
    UCSR0B = (1 << TXEN0);                  /* Habilita TX no pino PD1 (D1) */
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00); /* Quadro 8N1 */
}

static void uart_tx_char(char c) {
    uint8_t sreg = SREG;
    cli();

    uint8_t next_head = (tx_head + 1U) & TX_BUF_MASK;
    if (next_head != tx_tail) {
        tx_buf[tx_head] = (uint8_t)c;
        tx_head = next_head;
        UCSR0B |= (1 << UDRIE0);
    }

    SREG = sreg;
}

static void uart_tx_string(const char *str) {
    while (*str) {
        uart_tx_char(*str++);
    }
}

static char *append_str(char *buf, const char *s) {
    while (*s) {
        *buf++ = *s++;
    }
    return buf;
}

static char *append_float(char *buf, float val) {
    if (val < 0.0f) {
        *buf++ = '-';
        val = -val;
    }

    int32_t escalado = (int32_t)(val * 100.0f + 0.5f);
    int32_t inteiro  = escalado / 100;
    int32_t frac     = escalado % 100;

    char temp[12];
    uint8_t idx = 0;
    if (inteiro == 0) {
        temp[idx++] = '0';
    } else {
        while (inteiro > 0) {
            temp[idx++] = '0' + (inteiro % 10);
            inteiro /= 10;
        }
    }
    while (idx > 0) {
        *buf++ = temp[--idx];
    }

    *buf++ = '.';
    *buf++ = '0' + (frac / 10);
    *buf++ = '0' + (frac % 10);
    return buf;
}

void telemetria_enviar(float distancia, float erro,
                       float termo_P, float termo_I, float termo_D,
                       float Kp, float Ki, float Kd) {
    char payload[128];
    char *p = payload;

    p = append_str(p, "{\"dist\":"); p = append_float(p, distancia);
    p = append_str(p, ",\"err\":");  p = append_float(p, erro);
    p = append_str(p, ",\"P\":");    p = append_float(p, termo_P);
    p = append_str(p, ",\"I\":");    p = append_float(p, termo_I);
    p = append_str(p, ",\"D\":");    p = append_float(p, termo_D);
    p = append_str(p, ",\"Kp\":");   p = append_float(p, Kp);
    p = append_str(p, ",\"Ki\":");   p = append_float(p, Ki);
    p = append_str(p, ",\"Kd\":");   p = append_float(p, Kd);
    p = append_str(p, "}\r\n");
    *p = '\0';

    uart_tx_string(payload);
}