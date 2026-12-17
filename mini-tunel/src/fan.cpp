#include "config.h"
#include "fan.h"

void fan_init(void) {
    /* Pino de sinal PWM 25 kHz (D3 / OC2B) como saida */
    FAN_PWM_DDR |= (1 << FAN_PWM_PIN);

    /* Pino opcional de corte 12V via MOSFET (D2) em nivel alto */
    FAN_PWR_DDR |= (1 << FAN_PWR_PIN);
    FAN_PWR_PORT |= (1 << FAN_PWR_PIN);

    /* Timer2 em Fast PWM (Modo 7: TOP = OCR2A), saida nao-invertida em OC2B (D3)
     * Frequencia = 16 MHz / (8 * (79 + 1)) = 25,0 kHz */
    TCCR2A = (1 << COM2B1) | (1 << WGM21) | (1 << WGM20);
    TCCR2B = (1 << WGM22) | (1 << CS21);
    OCR2A = TIMER2_TOP_25KHZ;
    OCR2B = 0;
}

void fan_definir_velocidade(uint8_t percentual) {
    if (percentual > 100U) {
        percentual = 100U;
    }

    if (percentual == 0U) {
        FAN_PWR_PORT &= ~(1 << FAN_PWR_PIN);
        OCR2B = 0;
        return;
    }

    FAN_PWR_PORT |= (1 << FAN_PWR_PIN);
    OCR2B = (uint8_t)(((uint16_t)percentual * TIMER2_TOP_25KHZ) / 100U);
}