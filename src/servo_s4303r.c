#include "config.h"
#include "servo_s4303r.h"
#include "pwm_timer1.h"
#include <util/delay.h>

void servo_init(void) {
    pwm_timer1_init_50hz();
    servo_stop();
}

void servo_stop(void) {
    pwm_timer1_set_pulse_us(SERVO_PULSE_NEUTRAL_US);
}

void servo_set_pulse_us(uint16_t pulse_us) {
    if (pulse_us < SERVO_PULSE_MIN_US) {
        pulse_us = SERVO_PULSE_MIN_US;
    } else if (pulse_us > SERVO_PULSE_MAX_US) {
        pulse_us = SERVO_PULSE_MAX_US;
    }

    pwm_timer1_set_pulse_us(pulse_us);
}

void servo_set_velocity(int8_t velocity_percent) {
    if (velocity_percent > 100) {
        velocity_percent = 100;
    } else if (velocity_percent < -100) {
        velocity_percent = -100;
    }

    if (velocity_percent == 0) {
        servo_stop();
        return;
    }

    /* Cada 1% corresponde a 5 us em torno de 1500 us (+/- 500 us no total) */
    int16_t offset_us = (int16_t)velocity_percent * 5;
    uint16_t target_us = (uint16_t)((int16_t)SERVO_PULSE_NEUTRAL_US + offset_us);

    pwm_timer1_set_pulse_us(target_us);
}

void servo_tilt_pulse(int8_t velocity_percent, uint16_t duration_ms) {
    servo_set_velocity(velocity_percent);

    while (duration_ms > 0U) {
        _delay_ms(1);
        duration_ms--;
    }

    servo_stop();
}