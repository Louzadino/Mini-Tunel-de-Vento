#include "config.h"
#include "telemetria.h"
#include "hcsr04.h"
#include "fan.h"
#include "pid.h"
#include "servo.h"
#include "lcd.h"
#include "encoder.h"
#include <avr/interrupt.h>
#include <util/delay.h>
#include <stdint.h>

#ifndef LCD_DIVISOR_CICLOS
#define LCD_DIVISOR_CICLOS          4U      /* 100 ms (4 * 25 ms) */
#endif

#ifndef TELEMETRIA_DIVISOR_CICLOS
#define TELEMETRIA_DIVISOR_CICLOS   8U      /* 200 ms (8 * 25 ms = 5 Hz) */
#endif

static void botoes_init(void) {
    BTN_DDR &= ~((1 << BTN_ESQ_PIN) | (1 << BTN_DIR_PIN));
    BTN_PORT |= (1 << BTN_ESQ_PIN) | (1 << BTN_DIR_PIN);
}

static Servo_Direcao botoes_ler_direcao(void) {
    uint8_t esq = !(BTN_PIN_REG & (1 << BTN_ESQ_PIN));
    uint8_t dir = !(BTN_PIN_REG & (1 << BTN_DIR_PIN));

    if (esq && !dir) {
        return SERVO_ESQUERDA;
    }
    if (dir && !esq) {
        return SERVO_DIREITA;
    }
    return SERVO_PARADO;
}

int main(void) {
    PID_Controlador pid;
    uint8_t contador_lcd = 0;
    uint8_t contador_telemetria = 0;
    float erro_atual = 0.0f;

    telemetria_init();
    hcsr04_init();
    fan_init();
    servo_init();
    botoes_init();
    lcd_init();

    encoder_init(PID_KP, PID_KI, PID_KD);
    pid_inicializar(&pid, PID_KP, PID_KI, PID_KD, PID_SETPOINT_CM, PID_SAIDA_MIN, PID_SAIDA_MAX);

    /* Exibe os ganhos iniciais e o erro no LCD logo ao ligar */
    imprime_pid(pid.kp, pid.ki, pid.kd, erro_atual,
                encoder_obter_selecionado(), encoder_esta_editando());

    /* Habilita interrupcoes globais (encoder rotativo + ISR da UART) */
    sei();

    while (1) {
        /* 1. Processa navegacao/edicao de Kp, Ki, Kd pelo encoder */
        if (encoder_processar()) {
            ler_ganhos_seguros(&pid.kp, &pid.ki, &pid.kd);
            if (pid.ki == 0.0f) {
                pid.integral = 0.0f;
            }
        }

        /* 2. Atualiza display LCD a cada 100 ms (4 * 25 ms) */
        if (++contador_lcd >= LCD_DIVISOR_CICLOS) {
            contador_lcd = 0;
            imprime_pid(pid.kp, pid.ki, pid.kd, erro_atual,
                        encoder_obter_selecionado(),
                        encoder_esta_editando());
        }

        /* 3. Controle manual da inclinacao via push buttons */
        Servo_Direcao dir_servo = botoes_ler_direcao();
        servo_mover(dir_servo);

        /* 4. Controle PID da bolinha e envio da telemetria JSON */
        float distancia_cm = hcsr04_ler_cm();

        if (distancia_cm > 0.0f && distancia_cm < 100.0f) {
            erro_atual = distancia_cm - pid.setpoint;

            float pwm_calculado = pid_calcular(&pid, distancia_cm, LOOP_DT_SEGUNDOS);
            fan_definir_velocidade((uint8_t)pwm_calculado);

            if (++contador_telemetria >= TELEMETRIA_DIVISOR_CICLOS) {
                contador_telemetria = 0;
                telemetria_enviar(
                    distancia_cm,
                    erro_atual,
                    pid_get_termo_P(),
                    pid_get_termo_I(),
                    pid_get_termo_D(),
                    pid.kp,
                    pid.ki,
                    pid.kd
                );
            }
        }

        _delay_ms(LOOP_DT_MS);
    }

    return 0;
}