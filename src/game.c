/*
 * =====================================================================================
 *
 *       Filename:  game.c
 *    Description:  Funções do jogo estilo Whac-a-Mole
 *         Author:  José Adrian 
 *   Organization:  UFC-Quixadá
 * =====================================================================================
 */

#include "game.h"
#include "timers.h"
#include "uart.h"

static int pontos = 0;
static int contador_led = 0;
ucPinNumber leds[] = {13, 12, 15, 14};  // GPIO1_[13,12,15,14]

void tocar_buzzer_inicio(void) {
    // Buzzer desativado por escolha
}

void tocar_buzzer_erro(void) {
    // Buzzer desativado por escolha
}

// Simula LED aleatório de forma sequencial (0 → 1 → 2 → 3 → 0...)
ucPinNumber acender_led_aleatorio(void) {
    contador_led = (contador_led + 1) % 4;
    ucPinNumber led = leds[contador_led];
    GpioSetPinValue(GPIO1, led, HIGH);
    return led;
}

// Verifica se botão correspondente ao LED aceso foi pressionado

int verificar_botao_pressionado(ucPinNumber led_esperado, unsigned int tempo_limite) {
    HWREG(SOC_DMTIMER_7_REGS + DMTIMER_TCRR) = 0;

    while (HWREG(SOC_DMTIMER_7_REGS + DMTIMER_TCRR) < tempo_limite) {
        if (GpioGetPinValue(GPIO1, led_esperado)) {
            return 1;  // Acertou o botão correspondente
        }
    }
    return 0; // Tempo esgotado ou botão errado
}
/*int verificar_botao_pressionado(ucPinNumber led_esperado, unsigned int tempo_limite) {
    HWREG(SOC_DMTIMER_7_REGS + DMTIMER_TCRR) = 0;

    while (HWREG(SOC_DMTIMER_7_REGS + DMTIMER_TCRR) < tempo_limite) {
        if (GpioGetPinValue(GPIO1, led_esperado)) {
            // Garante que o botão permaneça pressionado
            if (GpioGetPinValue(GPIO1, led_esperado)) {
                GpioSetPinValue(GPIO1, led_esperado, LOW); // apaga LED
                return 1; // correto
            }
        }
    }

    return 0; // errou (tempo esgotado ou botão errado)
}*/


void aumentar_pontuacao(void) {
    pontos++;
}

void exibir_pontuacao(void) {
    putString(UART0, "Pontuacao atual: ", 17);
    if (pontos < 10) {
        putCh(UART0, pontos + '0');
    } else {
        putCh(UART0, (pontos / 10) + '0');
        putCh(UART0, (pontos % 10) + '0');
    }
    putString(UART0, "\r\n", 2);
}

void exibir_pontuacao_final(void) {
    putString(UART0, "Pontuacao final: ", 17);
    if (pontos < 10) {
        putCh(UART0, pontos + '0');
    } else {
        putCh(UART0, (pontos / 10) + '0');
        putCh(UART0, (pontos % 10) + '0');
    }
    putString(UART0, "\r\n", 2);

    pontos = 0; // Reinicia a pontuação ao final
}
