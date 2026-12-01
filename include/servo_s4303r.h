#ifndef SERVO_S4303R_H
#define SERVO_S4303R_H

#include <stdint.h>

void servo_init(void);
void servo_stop(void);
void servo_set_pulse_us(uint16_t pulse_us);
void servo_set_velocity(int8_t velocity_percent);
void servo_tilt_pulse(int8_t velocity_percent, uint16_t duration_ms);

#endif /* SERVO_S4303R_H */