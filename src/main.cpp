#include "config.h"
#include <util/delay.h>
#include "fan_l298n.h"
#include "servo_s4303r.h"

int main(void) {
    /* 1. Trava o SM-S4303R imediatamente em 1500 us (neutro) e desliga a ventoinha */
    servo_init();
    fan_init();

    while (1) {
        /* Pausa inicial com atuadores em repouso */
        fan_stop();
        servo_stop();
        _delay_ms(2000);

        /* Kickstart em 100% por 800 ms para vencer a inercia da ventoinha */
        fan_set_speed_percent(100);
        _delay_ms(800);

        /* Rampa de teste do fluxo de ar da ventoinha */
        fan_set_speed_percent(40);
        _delay_ms(3000);

        fan_set_speed_percent(60);
        _delay_ms(3000);

        fan_set_speed_percent(80);
        _delay_ms(3000);

        /* Pulso suave de inclinacao da maquete com a ventoinha em regime (80%).
         * Comente as linhas abaixo caso queira testar apenas a ventoinha isolada. */
        servo_tilt_pulse(30, 400);
        _delay_ms(2000);
        servo_tilt_pulse(-30, 400);
        _delay_ms(2000);

        /* Potencia maxima da ventoinha antes de reiniciar o ciclo */
        fan_set_speed_percent(100);
        _delay_ms(3000);
    }

    return 0;
}