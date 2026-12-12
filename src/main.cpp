#include "config.h"
#include "uart.h"
#include "hcsr04.h"
#include "fan.h"
#include "pid.h"
#include "servo.h"
#include <util/delay.h>
#include <stdint.h>

static void botoes_init(void) {
    /* Configura D3 e D5 como entrada e ativa os resistores pull-up internos */
    BTN_DDR &= ~((1 << BTN_ESQ_PIN) | (1 << BTN_DIR_PIN));
    BTN_PORT |= (1 << BTN_ESQ_PIN) | (1 << BTN_DIR_PIN);
}

static Servo_Direcao botoes_ler_direcao(void) {
    /* Nivel logico 0 significa botao pressionado (fechado para GND) */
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

    uart_init();
    hcsr04_init();
    fan_init();
    servo_init();
    botoes_init();

    pid_inicializar(&pid, PID_KP, PID_KI, PID_KD, PID_SETPOINT_CM, 0.0f, 100.0f);

    uart_enviar_texto("Dist(cm) | Alvo(cm) | PWM(%) | Servo\r\n");

    while (1) {
        /* 1. Controle manual do servo via push buttons */
        Servo_Direcao dir_servo = botoes_ler_direcao();
        servo_mover(dir_servo);

        /* 2. Controle PID da bolinha */
        float distancia_cm = hcsr04_ler_cm();

        if (distancia_cm > 0.0f && distancia_cm < 100.0f) {
            float pwm_calculado = pid_calcular(&pid, distancia_cm, LOOP_DT_SEGUNDOS);
            fan_definir_velocidade((uint8_t)pwm_calculado);

            uart_enviar_float(distancia_cm);
            uart_enviar_texto("    | ");
            uart_enviar_float(pid.setpoint);
            uart_enviar_texto("    | ");
            uart_enviar_float(pwm_calculado);
            uart_enviar_texto("  | ");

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