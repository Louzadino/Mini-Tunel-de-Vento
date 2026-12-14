#include "config.h"
#include "encoder.h"
#include <avr/io.h>
#include <avr/interrupt.h>

/* Passos de ajuste ao girar o encoder no modo edicao (*) */
#define PASSO_KP                0.10f
#define PASSO_KI                0.05f
#define PASSO_KD                0.05f

#define KP_MAX                  50.0f
#define KI_MAX                  20.0f
#define KD_MAX                  20.0f

#define BTN_DEBOUNCE_CICLOS     8U      /* 8 * 25 ms = 200 ms de trava anti-repique */

/* Tabela de decodificacao em quadratura (Gray code) */
static const int8_t tabela_quadratura[16] = {
     0, -1,  1,  0,
     1,  0,  0, -1,
    -1,  0,  0,  1,
     0,  1, -1,  0
};

static volatile uint8_t estado_ab_anterior = 0;
static volatile int8_t acumulador_pulso = 0;
static volatile int8_t passos_pendentes = 0;

static float kp_atual = 0.0f;
static float ki_atual = 0.0f;
static float kd_atual = 0.0f;

static uint8_t selecionado = 0;         /* 0 = Kp, 1 = Ki, 2 = Kd */
static uint8_t editando = 0;            /* 0 = seleciona constante (>), 1 = edita valor (*) */

static uint8_t btn_estava_pressionado = 0;
static uint8_t btn_cooldown = 0;

ISR(PCINT1_vect) {
    uint8_t leitura = ENC_PIN_REG;
    uint8_t clk = (leitura >> ENC_CLK_PIN) & 0x01U;
    uint8_t dt  = (leitura >> ENC_DT_PIN)  & 0x01U;
    uint8_t estado_ab = (uint8_t)((clk << 1) | dt);

    uint8_t indice = (uint8_t)((estado_ab_anterior << 2) | estado_ab);
    int8_t delta = tabela_quadratura[indice];
    estado_ab_anterior = estado_ab;

    if (delta != 0) {
        acumulador_pulso += delta;
        if (acumulador_pulso >= 4) {
            passos_pendentes++;
            acumulador_pulso = 0;
        } else if (acumulador_pulso <= -4) {
            passos_pendentes--;
            acumulador_pulso = 0;
        }
    }
}

static float limitar_float(float valor, float minimo, float maximo) {
    if (valor < minimo) return minimo;
    if (valor > maximo) return maximo;
    return valor;
}

void encoder_init(float kp_inicial, float ki_inicial, float kd_inicial) {
    kp_atual = kp_inicial;
    ki_atual = ki_inicial;
    kd_atual = kd_inicial;

    selecionado = 0;
    editando = 0;
    btn_estava_pressionado = 0;
    btn_cooldown = 0;

    /* Configura CLK (A0), DT (A1) e SW (A2) como ENTRADAS com pull-up interno */
    ENC_DDR &= ~((1 << ENC_CLK_PIN) | (1 << ENC_DT_PIN) | (1 << ENC_SW_PIN));
    ENC_PORT |= (1 << ENC_CLK_PIN) | (1 << ENC_DT_PIN) | (1 << ENC_SW_PIN);

    uint8_t leitura = ENC_PIN_REG;
    uint8_t clk = (leitura >> ENC_CLK_PIN) & 0x01U;
    uint8_t dt  = (leitura >> ENC_DT_PIN)  & 0x01U;
    estado_ab_anterior = (uint8_t)((clk << 1) | dt);
    acumulador_pulso = 0;
    passos_pendentes = 0;

    /* Habilita PCINT apenas para CLK (PCINT8) e DT (PCINT9) */
    PCICR |= (1 << PCIE1);
    PCMSK1 |= (1 << PCINT8) | (1 << PCINT9);
    PCMSK1 &= ~(1 << PCINT10);
}

uint8_t encoder_processar(void) {
    uint8_t ganhos_alterados = 0;

    /* 1. Leitura imediata de borda do botao SW (ativo em nivel baixo) */
    if (btn_cooldown > 0U) {
        btn_cooldown--;
    } else {
        uint8_t btn_pressionado = !(ENC_PIN_REG & (1 << ENC_SW_PIN)) ? 1U : 0U;

        if (btn_pressionado && !btn_estava_pressionado) {
            editando = editando ? 0U : 1U;
            btn_estava_pressionado = 1U;
            btn_cooldown = BTN_DEBOUNCE_CICLOS;
        } else if (!btn_pressionado && btn_estava_pressionado) {
            btn_estava_pressionado = 0U;
            btn_cooldown = BTN_DEBOUNCE_CICLOS;
        }
    }

    /* 2. Coleta atomica dos passos acumulados na interrupcao */
    uint8_t sreg = SREG;
    cli();
    int8_t passos = passos_pendentes;
    passos_pendentes = 0;
    SREG = sreg;

    if (passos == 0) {
        return 0;
    }

    /* 3. Aplica o giro conforme o modo ativo */
    if (!editando) {
        /* Modo selecao: move o cursor '>' entre P (0), I (1) e D (2) */
        if (passos > 0) {
            selecionado = (uint8_t)((selecionado + 1U) % 3U);
        } else {
            selecionado = (uint8_t)((selecionado + 2U) % 3U);
        }
    } else {
        /* Modo edicao: incrementa ou decrementa a constante selecionada */
        if (selecionado == 0U) {
            kp_atual = limitar_float(kp_atual + (PASSO_KP * (float)passos), 0.0f, KP_MAX);
        } else if (selecionado == 1U) {
            ki_atual = limitar_float(ki_atual + (PASSO_KI * (float)passos), 0.0f, KI_MAX);
        } else {
            kd_atual = limitar_float(kd_atual + (PASSO_KD * (float)passos), 0.0f, KD_MAX);
        }
        ganhos_alterados = 1;
    }

    return ganhos_alterados;
}

void ler_ganhos_seguros(float *kp, float *ki, float *kd) {
    uint8_t sreg = SREG;
    cli();
    *kp = kp_atual;
    *ki = ki_atual;
    *kd = kd_atual;
    SREG = sreg;
}

uint8_t encoder_obter_selecionado(void) {
    return selecionado;
}

uint8_t encoder_esta_editando(void) {
    return editando;
}