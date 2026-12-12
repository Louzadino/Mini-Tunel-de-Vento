#include "config.h"
#include "i2c.h"
#include <avr/io.h>
#include <util/delay.h>

#define I2C_TIMEOUT_TICKS   3000U

void inicializar_i2c(void) {
    /* Habilita pull-ups internos em PC4 (SDA) e PC5 (SCL) */
    PORTC |= (1 << PC4) | (1 << PC5);

    /* Prescaler = 1 e TWBR = 72 -> Clock I2C de 100 kHz a 16 MHz */
    TWSR = 0x00;
    TWBR = 72;
    TWCR = (1 << TWEN);
}

static void aguardar_twint(void) {
    uint16_t timeout = I2C_TIMEOUT_TICKS;
    while (!(TWCR & (1 << TWINT))) {
        if (--timeout == 0U) {
            /* Aborta e libera o barramento caso haja mau contato em SDA/SCL */
            TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);
            return;
        }
    }
}

void start_i2c(void) {
    TWCR = (1 << TWEN) | (1 << TWSTA) | (1 << TWINT);
    aguardar_twint();
}

void write_i2c(uint8_t data) {
    TWDR = data;
    TWCR = (1 << TWINT) | (1 << TWEN);
    aguardar_twint();
}

void stop_i2c(void) {
    TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);
    _delay_us(50);
}