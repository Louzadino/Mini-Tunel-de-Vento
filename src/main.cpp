#include "config.h"
#include "uart.h"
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
#define LCD_DIVISOR_CICLOS      4U      /* Atualiza o LCD a cada 100 ms (4 * 25 ms) */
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
    float erro_atual = 0.0f;

    uart_init();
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

    /* Habilita interrupcoes globais para o encoder rotativo */
    sei();

    uart_enviar_texto("Dist(cm) | Alvo(cm) | PWM(%) | Kp   | Ki   | Kd   | Servo\r\n");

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

        /* 4. Controle PID da bolinha */
        float distancia_cm = hcsr04_ler_cm();

        if (distancia_cm > 0.0f && distancia_cm < 100.0f) {
            erro_atual = distancia_cm - pid.setpoint;

            float pwm_calculado = pid_calcular(&pid, distancia_cm, LOOP_DT_SEGUNDOS);
            fan_definir_velocidade((uint8_t)pwm_calculado);

            uart_enviar_float(distancia_cm);
            uart_enviar_texto("    | ");
            uart_enviar_float(pid.setpoint);
            uart_enviar_texto("    | ");
            uart_enviar_float(pwm_calculado);
            uart_enviar_texto("  | ");
            uart_enviar_float(pid.kp);
            uart_enviar_texto(" | ");
            uart_enviar_float(pid.ki);
            uart_enviar_texto(" | ");
            uart_enviar_float(pid.kd);
            uart_enviar_texto(" | ");

            if (dir_servo == SERVO_ESQUERDA) {
                uart_enviar_texto("ESQ\r\n");
            } else if (dir_servo == SERVO_DIREITA) {
                uart_enviar_texto("DIR\r\n");
            } else {
                uart_enviar_texto("PAR\r\n");
            }
        }

        _delay_ms(LOOP_DT_MS);
    }

    return 0;
}