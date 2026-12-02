#include "config.h"
#include "uart.h"
#include <stdlib.h>

void uart_init(void) {
    /* Modo Double Speed (U2X0 = 1) com UBRR0 = 16 -> 115200 bps exatos a 16 MHz */
    UCSR0A = (1 << U2X0);
    UBRR0H = 0;
    UBRR0L = 16;

    UCSR0B = (1 << TXEN0);
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void uart_enviar_texto(const char *texto) {
    while (*texto) {
        while (!(UCSR0A & (1 << UDRE0)));
        UDR0 = *texto++;
    }
}

void uart_enviar_float(float valor) {
    char buffer[12];
    dtostrf(valor, 5, 1, buffer);   /* Formata com 1 casa decimal */
    uart_enviar_texto(buffer);
}