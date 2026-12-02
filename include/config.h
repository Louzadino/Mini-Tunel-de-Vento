#ifndef CONFIG_H
#define CONFIG_H

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>

/* =========================================================================
 * Mapeamento de Pinos - Ventoinha (L298N)
 * ========================================================================= */
#define FAN_DDR         DDRD
#define FAN_PORT        PORTD
#define FAN_IN1_PIN     PD2     /* Pino Digital 2 */
#define FAN_IN2_PIN     PD4     /* Pino Digital 4 */
#define FAN_ENA_PIN     PD6     /* Pino Digital 6 (OC0A - PWM Timer0) */

/* =========================================================================
 * Mapeamento de Pinos - Sensor Ultrassonico (HC-SR04)
 * ========================================================================= */
#define SENSOR_DDR      DDRB
#define SENSOR_PORT     PORTB
#define SENSOR_PIN_REG  PINB
#define SENSOR_TRIG_PIN PB0     /* Pino Digital 8 */
#define SENSOR_ECHO_PIN PB2     /* Pino Digital 10 */

/* =========================================================================
 * Parametros Iniciais de Teste do PID
 * ========================================================================= */
#define PID_SETPOINT_CM     15.0f   /* Distancia alvo do sensor (em cm) */
#define PID_KP              2.5f    /* Ganho Proporcional inicial */
#define PID_KI              0.8f    /* Ganho Integral inicial */
#define PID_KD              0.4f    /* Ganho Derivativo inicial */

#define LOOP_DT_MS          50U     /* Periodo de amostragem: 50 ms (20 Hz) */
#define LOOP_DT_SEGUNDOS    0.05f   /* 50 ms em segundos */

#endif /* CONFIG_H */