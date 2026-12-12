#ifndef I2C_H
#define I2C_H

#include <stdint.h>

void inicializar_i2c(void);
void start_i2c(void);
void write_i2c(uint8_t data);
void stop_i2c(void);

#endif /* I2C_H */