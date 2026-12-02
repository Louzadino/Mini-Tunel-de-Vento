#ifndef UART_H
#define UART_H

void uart_init(void);
void uart_enviar_texto(const char *texto);
void uart_enviar_float(float valor);

#endif /* UART_H */