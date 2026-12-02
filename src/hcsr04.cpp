#include "config.h"
#include "hcsr04.h"
#include <util/delay.h>
#include <stdint.h>

void hcsr04_init(void) {
    SENSOR_DDR |= (1 << SENSOR_TRIG_PIN);
    SENSOR_DDR &= ~(1 << SENSOR_ECHO_PIN);
    SENSOR_PORT &= ~(1 << SENSOR_TRIG_PIN);

    /* Timer1 livre com prescaler = 8 (1 tick = 0,5 us a 16 MHz) */
    TCCR1A = 0;
    TCCR1B = (1 << CS11);
}

float hcsr04_ler_cm(void) {
    /* Pulso de disparo de 10 us */
    SENSOR_PORT |= (1 << SENSOR_TRIG_PIN);
    _delay_us(10);
    SENSOR_PORT &= ~(1 << SENSOR_TRIG_PIN);

    /* Aguarda borda de subida do ECHO (timeout ~25 ms) */
    TCNT1 = 0;
    while (!(SENSOR_PIN_REG & (1 << SENSOR_ECHO_PIN))) {
        if (TCNT1 > 50000U) {
            return -1.0f;
        }
    }

    /* Mede duracao do pulso em nivel alto */
    TCNT1 = 0;
    while (SENSOR_PIN_REG & (1 << SENSOR_ECHO_PIN)) {
        if (TCNT1 > 50000U) {
            return -1.0f;
        }
    }

    uint16_t ticks = TCNT1;

    /* Usamos float para o PID nao sofrer saltos bruscos de 1 em 1 cm */
    return (float)ticks / 116.0f;
}