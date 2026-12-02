#include "config.h"
#include "fan.h"

void fan_init(void) {
    FAN_DDR |= (1 << FAN_IN1_PIN) | (1 << FAN_IN2_PIN) | (1 << FAN_ENA_PIN);
    FAN_PORT &= ~((1 << FAN_IN1_PIN) | (1 << FAN_IN2_PIN) | (1 << FAN_ENA_PIN));

    /* Timer0: Phase Correct PWM no pino 6 (OC0A) a ~3,92 kHz */
    OCR0A  = 0;
    TCCR0A = (1 << COM0A1) | (1 << WGM00);
    TCCR0B = (1 << CS01);
}

void fan_parar(void) {
    OCR0A = 0;
    FAN_PORT &= ~((1 << FAN_IN1_PIN) | (1 << FAN_IN2_PIN));
}

void fan_definir_velocidade(uint8_t porcentagem) {
    if (porcentagem > 100U) {
        porcentagem = 100U;
    }

    if (porcentagem == 0U) {
        fan_parar();
        return;
    }

    /* Sentido unico seguro: IN1 = 1, IN2 = 0 */
    FAN_PORT |= (1 << FAN_IN1_PIN);
    FAN_PORT &= ~(1 << FAN_IN2_PIN);

    OCR0A = (uint8_t)(((uint16_t)porcentagem * 255U) / 100U);
}