#include "config.h"
#include "pwm_timer1.h"
#include <util/atomic.h>

void pwm_timer1_init_50hz(void) {
    /* Habilita clock do Timer/Counter1 no Power Reduction Register */
    PRR &= ~(1 << PRTIM1);

    /* Configura PB1 (OC1A) como saida */
    SERVO_DDR |= (1 << SERVO_PIN);

    /* TOP = 39999 com prescaler 8 -> periodo exato de 20 ms (50 Hz) */
    ICR1 = 39999U;

    /* Nasce em ponto neutro (1500 us -> 3000 ticks de 0,5 us) */
    OCR1A = SERVO_PULSE_NEUTRAL_US * 2U;

    /* Modo 14: Fast PWM (TOP = ICR1), saida nao-invertida em OC1A */
    TCCR1A = (1 << COM1A1) | (1 << WGM11);
    TCCR1B = (1 << WGM13) | (1 << WGM12) | (1 << CS11);
}

void pwm_timer1_set_pulse_us(uint16_t pulse_us) {
    uint16_t ticks = pulse_us * 2U;

    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        OCR1A = ticks;
    }
}