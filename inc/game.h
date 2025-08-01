/*
 * =====================================================================================
 *
 *       Filename:  game.h
 *
 *    Description:  
 *
 *        Version:  1.0
 *        Created:  20/02/2022 10:50:03
 *       Revision:  none
 *       Compiler:  arm-none-eabi-gcc
 *
 *         Author: José Adrian 
 *   Organization:  UFC-Quixadá
 *
 * =====================================================================================
 */


 /*
#ifndef GAME_H_
#define GAME_H_
#include "uart.h"

void start_game(char);
void up();
void down();
void left();
void right();

#endif GAME_H_ */


#ifndef GAME_H
#define GAME_H

#include "gpio.h"

void tocar_buzzer_inicio(void); // (opcional, pode deixar vazia se não for usar buzzer)
void tocar_buzzer_erro(void);   // idem
ucPinNumber acender_led_aleatorio(void);
//int verificar_botao_pressionado(unsigned int tempo_limite);
int verificar_botao_pressionado(ucPinNumber led_esperado, unsigned int tempo_limite);
void aumentar_pontuacao(void);
void exibir_pontuacao(void);
void exibir_pontuacao_final(void);

#endif
