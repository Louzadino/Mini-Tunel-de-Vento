#ifndef CONFIG_H
#define CONFIG_H

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>

/* =========================================================================
 * Ponte H L298N - Ventoinha 12V (2 pinos, sentido unico)
 * IN1 -> PD2 (Arduino D2)
 * IN2 -> PD4 (Arduino D4)
 * ENA -> PD6 / OC0A (Arduino D6 - PWM Timer/Counter0)
 * ========================================================================= */
#define L298N_DDR               DDRD
#define L298N_PORT              PORTD

#define L298N_IN1_PIN           PD2
#define L298N_IN2_PIN           PD4
#define L298N_ENA_PIN           PD6

/* =========================================================================
 * Servo Motor de Rotacao Continua SM-S4303R (Inclinacao da maquete)
 * Sinal -> PB1 / OC1A (Arduino D9 - PWM 50 Hz Timer/Counter1)
 * ========================================================================= */
#define SERVO_DDR               DDRB
#define SERVO_PORT              PORTB
#define SERVO_PIN               PB1

#define SERVO_PULSE_MIN_US      1000U
#define SERVO_PULSE_NEUTRAL_US  1500U
#define SERVO_PULSE_MAX_US      2000U

#endif /* CONFIG_H */