#include "config.h"
#include "uart.h"
#include "hcsr04.h"
#include "fan.h"
#include "pid.h"
#include <util/delay.h>
#include <stdint.h>

int main(void) {
    PID_Controlador pid;

    uart_init();
    hcsr04_init();
    fan_init();

    pid_inicializar(&pid, PID_KP, PID_KI, PID_KD, PID_SETPOINT_CM, 0.0f, 100.0f);

    uart_enviar_texto("Dist(cm) | Alvo(cm) | PWM(%) | Kp   | Ki   | Kd\r\n");

    while (1) {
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
            uart_enviar_float(pid.kp);
            uart_enviar_texto(" | ");
            uart_enviar_float(pid.ki);
            uart_enviar_texto(" | ");
            uart_enviar_float(pid.kd);
            uart_enviar_texto("\r\n");
        }

        _delay_ms(LOOP_DT_MS);
    }

    return 0;
}