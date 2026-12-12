#ifndef CONFIG_H
#define CONFIG_H

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>

/* =========================================================================
 * Mapeamento de Pinos - Ventoinha 2 Pinos (Ponte H L298N)
 * ========================================================================= */
#define FAN_DDR                 DDRD
#define FAN_PORT                PORTD
#define FAN_IN1_PIN             PD2     /* Pino Digital 2 */
#define FAN_IN2_PIN             PD4     /* Pino Digital 4 */
#define FAN_ENA_PIN             PD6     /* Pino Digital 6 (OC0A - PWM Timer0) */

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
#define BTN_ESQ_PIN             PD3     /* Pino Digital 3 (pull-up interno) */
#define BTN_DIR_PIN             PD5     /* Pino Digital 5 (pull-up interno) */

/* =========================================================================
 * Mapeamento de Pinos - Encoder Rotativo (PORTC: A0, A1, A2)
 * ========================================================================= */
#define ENC_DDR                 DDRC
#define ENC_PORT                PORTC
#define ENC_PIN_REG             PINC
#define ENC_CLK_PIN             PC0     /* Pino Analogico A0 (PCINT8) */
#define ENC_DT_PIN              PC1     /* Pino Analogico A1 (PCINT9) */
#define ENC_SW_PIN              PC2     /* Pino Analogico A2 (Botao SEL/EDIT) */

/* =========================================================================
 * Parametros Calibrados do PID para o Angulo Inclinado
 * ========================================================================= */
#define PID_SETPOINT_CM         15.0f   /* Referencia no meio do tunel */
#define PID_PWM_BASE            68.0f   /* Equilibrio medido proximo a 17 cm */
#define PID_KP                  1.40f
#define PID_KI                  0.25f
#define PID_KD                  1.15f

#define LOOP_DT_MS              25U     /* 40 Hz */
#define LOOP_DT_SEGUNDOS        0.025f
#define LCD_DIVISOR_CICLOS      4U      /* Atualiza LCD a cada 100 ms (10 Hz) */

#endif /* CONFIG_H */