#ifndef PWM_TIMER1_H
#define PWM_TIMER1_H

#include <stdint.h>

void pwm_timer1_init_50hz(void);
void pwm_timer1_set_pulse_us(uint16_t pulse_us);

#endif /* PWM_TIMER1_H */