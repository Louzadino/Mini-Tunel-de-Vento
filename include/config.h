#ifndef CONFIG_H
#define CONFIG_H

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>

/* =========================================================================
 * Mapeamento de Pinos - Ventoinha 2 Pinos (Ponte H L298N)
 * ========================================================================= */
#define FAN_DDR             DDRD
#define FAN_PORT            PORTD
#define FAN_IN1_PIN         PD2     /* Pino Digital 2 */
#define FAN_IN2_PIN         PD4     /* Pino Digital 4 */
#define FAN_ENA_PIN         PD6     /* Pino Digital 6 (OC0A - PWM Timer0) */

/* =========================================================================
 * Mapeamento de Pinos - Sensor Ultrassonico (HC-SR04)
 * ========================================================================= */
#define SENSOR_DDR          DDRB
#define SENSOR_PORT         PORTB
#define SENSOR_PIN_REG      PINB
#define SENSOR_TRIG_PIN     PB0     /* Pino Digital 8 */
#define SENSOR_ECHO_PIN     PB2     /* Pino Digital 10 */

#define DISTANCIA_MIN_CM    3.0f
#define DISTANCIA_MAX_CM    36.0f

/* =========================================================================
 * Parametros Calibrados do PID (Ventoinha 2 Pinos)
 * ========================================================================= */
#define PID_SETPOINT_CM     15.0f   /* Referencia no meio do tunel */
#define PID_KP              2.50f   /* Vence rapidamente a zona morta inicial */
#define PID_KI              0.25f   /* Sustenta a bolinha nos 15 cm */
#define PID_KD              0.85f   /* Amortece a chegada no alvo */

#define LOOP_DT_MS          25U     /* 40 Hz: leitura e atuacao rapidas */
#define LOOP_DT_SEGUNDOS    0.025f

#endif /* CONFIG_H */