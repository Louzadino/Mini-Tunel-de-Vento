#include "config.h"
#include "servo.h"

void servo_init(void) {
    /* Configura D9 (PB1 / OC1A) como saida */
    SERVO_DDR |= (1 << SERVO_PIN);

    /* Timer1 no Modo 14 (Fast PWM com TOP = ICR1):
     * - COM1A1: PWM nao-invertido no pino D9 (OC1A)
     * - WGM13:0 = 1110: Fast PWM ate ICR1
     * - CS11: Prescaler = 8 (1 tick = 0,5 us a 16 MHz)
     * - ICR1 = 39999 -> Periodo = 40000 * 0,5 us = 20 ms (50 Hz)
     */
    ICR1 = TIMER1_TOP_50HZ;
    OCR1A = SERVO_PULSO_PARADO_US * 2U;
    TCCR1A = (1 << COM1A1) | (1 << WGM11);
    TCCR1B = (1 << WGM13) | (1 << WGM12) | (1 << CS11);
}

void servo_definir_pulso_us(uint16_t pulso_us) {
    if (pulso_us < 1000U) {
        pulso_us = 1000U;
    } else if (pulso_us > 2000U) {
        pulso_us = 2000U;
    }

    /* Multiplica por 2 porque cada tick do Timer1 vale 0,5 us */
    OCR1A = pulso_us * 2U;
}

void servo_mover(Servo_Direcao direcao) {
    switch (direcao) {
        case SERVO_ESQUERDA:
            servo_definir_pulso_us(SERVO_PULSO_PARADO_US + SERVO_VELOCIDADE_US);
            break;

        case SERVO_DIREITA:
            servo_definir_pulso_us(SERVO_PULSO_PARADO_US - SERVO_VELOCIDADE_US);
            break;

        case SERVO_PARADO:
        default:
            servo_definir_pulso_us(SERVO_PULSO_PARADO_US);
            break;
    }
}