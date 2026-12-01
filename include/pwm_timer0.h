#ifndef PWM_TIMER0_H
#define PWM_TIMER0_H

#include <stdint.h>

void pwm_timer0_init(void);
void pwm_timer0_set_duty_raw(uint8_t value);

#endif /* PWM_TIMER0_H */