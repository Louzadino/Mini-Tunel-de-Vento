#ifndef FAN_L298N_H
#define FAN_L298N_H

#include <stdint.h>

void fan_init(void);
void fan_set_speed_percent(uint8_t percent);
void fan_stop(void);

#endif /* FAN_L298N_H */