#include "config.h"
#include "fan.h"

void fan_init(void) {
    /* Configura IN1 (D2), IN2 (D4) e ENA (D6 / OC0A) como saida */
    FAN_DDR |= (1 << FAN_IN1_PIN) | (1 << FAN_IN2_PIN) | (1 << FAN_ENA_PIN);

    /* Define sentido de rotacao para soprar dentro do tunel (IN1 = 1, IN2 = 0) */
    FAN_PORT |= (1 << FAN_IN1_PIN);
    FAN_PORT &= ~(1 << FAN_IN2_PIN);

    /* Timer0 no Modo 3 (Fast PWM 8-bit, TOP = 0xFF):
     * - COM0A1: PWM nao-invertido no pino D6 (OC0A)
     * - WGM01:0 = 11: Fast PWM ate 255
     * - CS01: Prescaler = 8 (~7,8 kHz)
     */
    OCR0A  = 0;
    TCCR0A = (1 << COM0A1) | (1 << WGM01) | (1 << WGM00);
    TCCR0B = (1 << CS01);
}

void fan_parar(void) {
    OCR0A = 0;
}

void fan_definir_velocidade(uint8_t porcentagem) {
    if (porcentagem > 100U) {
        porcentagem = 100U;
    }

    /* Mapeia 0..100% para 0..255 (resolucao completa de 8 bits do OCR0A) */
    OCR0A = (uint8_t)(((uint16_t)porcentagem * 255U) / 100U);
}