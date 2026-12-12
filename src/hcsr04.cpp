#include "config.h"
#include "hcsr04.h"
#include <util/delay.h>
#include <stdint.h>

static float hist_leituras[3] = {15.0f, 15.0f, 15.0f};
static uint8_t indice_hist = 0;
static float ultima_valida = 15.0f;
static uint8_t inicializado = 0;

static float mediana_de_tres(float a, float b, float c) {
    if ((a <= b && b <= c) || (c <= b && b <= a)) return b;
    if ((b <= a && a <= c) || (c <= a && a <= b)) return a;
    return c;
}

void hcsr04_init(void) {
    SENSOR_DDR |= (1 << SENSOR_TRIG_PIN);
    SENSOR_DDR &= ~(1 << SENSOR_ECHO_PIN);
    SENSOR_PORT &= ~(1 << SENSOR_TRIG_PIN);

    /* Timer1 livre com prescaler = 8 (1 tick = 0,5 us a 16 MHz) */
    TCCR1A = 0;
    TCCR1B = (1 << CS11);
}

static float hcsr04_disparo_unico_cm(void) {
    SENSOR_PORT |= (1 << SENSOR_TRIG_PIN);
    _delay_us(10);
    SENSOR_PORT &= ~(1 << SENSOR_TRIG_PIN);

    TCNT1 = 0;
    while (!(SENSOR_PIN_REG & (1 << SENSOR_ECHO_PIN))) {
        if (TCNT1 > 50000U) return -1.0f;
    }

    TCNT1 = 0;
    while (SENSOR_PIN_REG & (1 << SENSOR_ECHO_PIN)) {
        if (TCNT1 > 50000U) return -1.0f;
    }

    return (float)TCNT1 / 116.0f;
}

float hcsr04_ler_cm(void) {
    float leitura = hcsr04_disparo_unico_cm();

    if (leitura < 0.0f || leitura > DISTANCIA_MAX_CM) {
        return ultima_valida;
    }

    if (leitura < DISTANCIA_MIN_CM) {
        leitura = DISTANCIA_MIN_CM;
    }

    if (!inicializado) {
        hist_leituras[0] = leitura;
        hist_leituras[1] = leitura;
        hist_leituras[2] = leitura;
        ultima_valida = leitura;
        inicializado = 1;
        return ultima_valida;
    }

    hist_leituras[indice_hist] = leitura;
    indice_hist = (indice_hist + 1U) % 3U;

    /* Mediana pura de 3 amostras: filtra ecos isolados sem congelar a distancia */
    ultima_valida = mediana_de_tres(hist_leituras[0], hist_leituras[1], hist_leituras[2]);
    return ultima_valida;
}