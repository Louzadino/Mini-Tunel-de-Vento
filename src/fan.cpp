#include "config.h"
#include "fan.h"
#include <avr/io.h>

void fan_init(void) {
    /* Configura D3 (OC2B) como saida PWM e D2 como controle de corte de energia */
    FAN_PWM_DDR |= (1 << FAN_PWM_PIN);
    FAN_PWR_DDR |= (1 << FAN_PWR_PIN);
    FAN_PWR_PORT &= ~(1 << FAN_PWR_PIN);

    /* Timer2 no Modo 7 (Fast PWM com TOP = OCR2A):
     * - COM2B1: PWM nao-invertido no pino D3 (OC2B)
     * - WGM22:0 = 111: Fast PWM ate OCR2A
     * - CS21: Prescaler = 8 (2 MHz) -> OCR2A = 79 gera exatos 25,0 kHz
     */
    OCR2A = TIMER2_TOP_25KHZ;
    OCR2B = 0;
    TCCR2A = (1 << COM2B1) | (1 << WGM21) | (1 << WGM20);
    TCCR2B = (1 << WGM22) | (1 << CS21);
}

void fan_definir_velocidade(uint8_t percentual) {
    if (percentual > 100U) {
        percentual = 100U;
    }

    /* Se o PID pedir <= 2%, corta o MOSFET de 12V para parar a helice de verdade */
    if (percentual <= 2U) {
        FAN_PWR_PORT &= ~(1 << FAN_PWR_PIN);
        OCR2B = 0;
        return;
    }

    /* Energiza a ventoinha e aplica o ciclo de trabalho proporcional (0..79) */
    FAN_PWR_PORT |= (1 << FAN_PWR_PIN);
    OCR2B = (uint8_t)(((uint16_t)percentual * TIMER2_TOP_25KHZ) / 100U);
}