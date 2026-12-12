#include "config.h"
#include "encoder.h"
#include <avr/io.h>
#include <avr/interrupt.h>

#define PASSO_PID           0.05f
#define DEBOUNCE_CICLOS     8U      /* 8 * 25 ms = 200 ms */

static volatile int8_t delta_encoder = 0;
static volatile uint8_t clk_anterior = 1;

static float enc_kp = PID_KP;
static float enc_ki = PID_KI;
static float enc_kd = PID_KD;

static ParametroPID param_selecionado = PARAM_KP;
static uint8_t modo_edicao = 0;

void encoder_init(float kp_inicial, float ki_inicial, float kd_inicial) {
    enc_kp = kp_inicial;
    enc_ki = ki_inicial;
    enc_kd = kd_inicial;

    /* Configura A0 (CLK), A1 (DT) e A2 (SW) como entrada com pull-up interno */
    ENC_DDR &= ~((1 << ENC_CLK_PIN) | (1 << ENC_DT_PIN) | (1 << ENC_SW_PIN));
    ENC_PORT |= (1 << ENC_CLK_PIN) | (1 << ENC_DT_PIN) | (1 << ENC_SW_PIN);

    clk_anterior = (ENC_PIN_REG & (1 << ENC_CLK_PIN)) ? 1U : 0U;

    /* Habilita interrupcao PCINT1 apenas no pino CLK (A0 / PCINT8) */
    PCICR |= (1 << PCIE1);
    PCMSK1 |= (1 << PCINT8);
}

ISR(PCINT1_vect) {
    uint8_t clk_atual = (ENC_PIN_REG & (1 << ENC_CLK_PIN)) ? 1U : 0U;

    /* Detecta borda de descida do CLK (equivalente ao INT0 ISC01=1 do codigo original) */
    if (!clk_atual && clk_anterior) {
        if (ENC_PIN_REG & (1 << ENC_DT_PIN)) {
            delta_encoder++;
        } else {
            delta_encoder--;
        }
    }
    clk_anterior = clk_atual;
}

static void atualizar_valor_parametro(ParametroPID param, float delta) {
    if (param == PARAM_KP) {
        enc_kp += delta;
        if (enc_kp < 0.0f) enc_kp = 0.0f;
    } else if (param == PARAM_KI) {
        enc_ki += delta;
        if (enc_ki < 0.0f) enc_ki = 0.0f;
    } else if (param == PARAM_KD) {
        enc_kd += delta;
        if (enc_kd < 0.0f) enc_kd = 0.0f;
    }
}

uint8_t encoder_processar(void) {
    static uint8_t botao_anterior = 0;
    static uint8_t cooldown_botao = 0;
    uint8_t ganhos_alterados = 0;

    if (cooldown_botao > 0U) {
        cooldown_botao--;
    }

    /* 1. Consome passos acumulados pela ISR de forma atomica */
    uint8_t sreg = SREG;
    cli();
    int8_t passo_lido = delta_encoder;
    delta_encoder = 0;
    SREG = sreg;

    if (passo_lido != 0) {
        if (!modo_edicao) {
            int8_t prox = (int8_t)param_selecionado + passo_lido;
            while (prox < 0) {
                prox += 3;
            }
            while (prox > (int8_t)PARAM_KD) {
                prox -= 3;
            }
            param_selecionado = (ParametroPID)prox;
        } else {
            atualizar_valor_parametro(param_selecionado, (float)passo_lido * PASSO_PID);
            ganhos_alterados = 1;
        }
    }

    /* 2. Borda de descida nao-bloqueante no botao SW (A2) para alternar SEL / EDIT */
    uint8_t botao_atual = !(ENC_PIN_REG & (1 << ENC_SW_PIN));
    if (botao_atual && !botao_anterior && (cooldown_botao == 0U)) {
        modo_edicao = !modo_edicao;
        cooldown_botao = DEBOUNCE_CICLOS;
    }
    botao_anterior = botao_atual;

    return ganhos_alterados;
}

void ler_ganhos_seguros(float *kp, float *ki, float *kd) {
    *kp = enc_kp;
    *ki = enc_ki;
    *kd = enc_kd;
}

ParametroPID encoder_obter_selecionado(void) {
    return param_selecionado;
}

uint8_t encoder_esta_editando(void) {
    return modo_edicao;
}