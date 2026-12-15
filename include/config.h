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
 * Mapeamento de Pinos - Encoder Rotativo (PORTC: A0, A1, A2)
 * ========================================================================= */
#define ENC_DDR                 DDRC
#define ENC_PORT                PORTC
#define ENC_PIN_REG             PINC
#define ENC_CLK_PIN             PC0     /* Pino Analogico A0 (PCINT8) */
#define ENC_DT_PIN              PC1     /* Pino Analogico A1 (PCINT9) */
#define ENC_SW_PIN              PC2     /* Pino Analogico A2 (Botao SEL/EDIT) */

/* =========================================================================
 * Mapeamento de Pinos - Display LCD 16x2 (Modo Paralelo 4 Bits)
 * ========================================================================= */
#define LCD_RS_DDR              DDRD
#define LCD_RS_PORT             PORTD
#define LCD_RS_PIN              PD6     /* Pino Digital 6 */

#define LCD_E_DDR               DDRD
#define LCD_E_PORT              PORTD
#define LCD_E_PIN               PD7     /* Pino Digital 7 */

#define LCD_D4_DDR              DDRB
#define LCD_D4_PORT             PORTB
#define LCD_D4_PIN              PB3     /* Pino Digital 11 */

#define LCD_D5_DDR              DDRB
#define LCD_D5_PORT             PORTB
#define LCD_D5_PIN              PB4     /* Pino Digital 12 */

#define LCD_D6_DDR              DDRB
#define LCD_D6_PORT             PORTB
#define LCD_D6_PIN              PB5     /* Pino Digital 13 */

#define LCD_D7_DDR              DDRC
#define LCD_D7_PORT             PORTC
#define LCD_D7_PIN              PC5     /* Pino Analogico A5 (GPIO digital) */

/* =========================================================================
 * Parametros Calibrados do PID (Ventoinha 4 Pinos - Angulo Atual)
 * ========================================================================= */
#define PID_SETPOINT_CM         15.0f   /* Referencia no meio do tunel */
#define PID_PWM_BASE            37.0f   /* Ponto de partida abaixo de 39.6% */
#define PID_SAIDA_MIN           15.0f   /* Permite reduzir fluxo para a bolinha descer */
#define PID_SAIDA_MAX           85.0f   /* Limita o impulso na subida */

#define PID_KP                  1.20f   /* Forca suficiente para trazer ao centro */
#define PID_KI                  0.00f   /* Manter zerado ate estabilizar no meio */
#define PID_KD                  0.90f   /* Amortecimento sem disparar com jitter de 0.8 cm */

#define LOOP_DT_MS              25U     /* 40 Hz */
#define LOOP_DT_SEGUNDOS        0.025f
#define LCD_DIVISOR_CICLOS      4U      /* Atualiza LCD a cada 100 ms (10 Hz) */

/* =========================================================================
 * Configuracao da Telemetria UART (USART0 -> ESP32 / Node-RED)
 * ========================================================================= */
#define TELEMETRIA_BAUD             9600UL
#define TELEMETRIA_DIVISOR_CICLOS   8U      /* 8 * 25 ms = 200 ms (5 Hz) */

#endif /* CONFIG_H */