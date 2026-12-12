#ifndef CONFIG_H
#define CONFIG_H

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>

/* =========================================================================
 * Mapeamento de Pinos - Ventoinha 4 Pinos PWM (25 kHz no Timer2)
 * ========================================================================= */
#define FAN_PWM_DDR             DDRD
#define FAN_PWM_PIN             PD3     /* Pino Digital 3 (OC2B - PWM 25 kHz) */
#define FAN_PWR_DDR             DDRD
#define FAN_PWR_PORT            PORTD
#define FAN_PWR_PIN             PD2     /* Pino Digital 2 (Gate do MOSFET de corte 12V) */
#define TIMER2_TOP_25KHZ        79U     /* 16 MHz / (8 * (79 + 1)) = 25,0 kHz */

/* =========================================================================
 * Mapeamento de Pinos - Sensor Ultrassonico (HC-SR04)
 * ========================================================================= */
#define SENSOR_DDR              DDRB
#define SENSOR_PORT             PORTB
#define SENSOR_PIN_REG          PINB
#define SENSOR_TRIG_PIN         PB0     /* Pino Digital 8 */
#define SENSOR_ECHO_PIN         PB2     /* Pino Digital 10 */

#define DISTANCIA_MIN_CM        3.0f
#define DISTANCIA_MAX_CM        36.0f

/* =========================================================================
 * Mapeamento de Pinos - Servo Motor 360 (SM-S4303R) e Botoes
 * ========================================================================= */
#define SERVO_DDR               DDRB
#define SERVO_PORT              PORTB
#define SERVO_PIN               PB1     /* Pino Digital 9 (OC1A - PWM 50 Hz Timer1) */
#define TIMER1_TOP_50HZ         39999U  /* 20 ms a 16 MHz com prescaler 8 */
#define SERVO_PULSO_PARADO_US   1500U   /* Ponto neutro do servo 360 */
#define SERVO_VELOCIDADE_US     150U    /* Velocidade suave ao segurar o botao */

#define BTN_DDR                 DDRD
#define BTN_PORT                PORTD
#define BTN_PIN_REG             PIND
#define BTN_ESQ_PIN             PD4     /* Pino Digital 4 (pull-up interno) */
#define BTN_DIR_PIN             PD5     /* Pino Digital 5 (pull-up interno) */

/* =========================================================================
 * Parametros Iniciais do PID para Ventoinha Maior (4 Pinos)
 * ========================================================================= */
#define PID_SETPOINT_CM         15.0f   /* Referencia no meio do tunel */
#define PID_PWM_BASE            28.0f   /* Base reduzida para ventoinha maior */
#define PID_KP                  1.10f
#define PID_KI                  0.20f
#define PID_KD                  1.65f   /* Derivativo maior para frear inercia */

#define LOOP_DT_MS              25U     /* 40 Hz */
#define LOOP_DT_SEGUNDOS        0.025f

#endif /* CONFIG_H */