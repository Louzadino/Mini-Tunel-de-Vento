#include "config.h"
#include "fan_l298n.h"
#include "pwm_timer0.h"

void fan_init(void) {
    /* Pinos de direcao IN1 e IN2 como saida */
    L298N_DDR |= (1 << L298N_IN1_PIN) | (1 << L298N_IN2_PIN);

    /* Inicia com a ponte H desligada */
    L298N_PORT &= ~((1 << L298N_IN1_PIN) | (1 << L298N_IN2_PIN));

    pwm_timer0_init();
}

void fan_set_speed_percent(uint8_t percent) {
    if (percent > 100U) {
        percent = 100U;
    }

    if (percent == 0U) {
        fan_stop();
        return;
    }

    /* Polaridade unica segura para ventoinha de 2 pinos: IN1 = 1, IN2 = 0 */
    L298N_PORT = (L298N_PORT | (1 << L298N_IN1_PIN)) & ~(1 << L298N_IN2_PIN);

    uint8_t duty_raw = (uint8_t)(((uint16_t)percent * 255U) / 100U);
    pwm_timer0_set_duty_raw(duty_raw);
}

void fan_stop(void) {
    pwm_timer0_set_duty_raw(0U);
    L298N_PORT &= ~((1 << L298N_IN1_PIN) | (1 << L298N_IN2_PIN));
}