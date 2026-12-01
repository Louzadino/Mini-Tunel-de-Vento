#include "config.h"
#include "pwm_timer0.h"

void pwm_timer0_init(void) {
    /* Habilita clock do Timer/Counter0 no Power Reduction Register */
    PRR &= ~(1 << PRTIM0);

    /* Configura PD6 (OC0A) como saida */
    L298N_DDR |= (1 << L298N_ENA_PIN);

    /* Inicia com duty cycle 0% */
    OCR0A = 0x00;

    /* Modo 1: Phase Correct PWM (TOP = 0xFF), saida nao-invertida em OC0A */
    TCCR0A = (1 << COM0A1) | (1 << WGM00);

    /* Prescaler N = 8 -> f_PWM = 16 MHz / (8 * 510) ~= 3,92 kHz */
    TCCR0B = (1 << CS01);
}

void pwm_timer0_set_duty_raw(uint8_t value) {
    OCR0A = value;
}