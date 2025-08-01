/*
 * =====================================================================================
 *
 *       Filename:  main.c
 *
 *    Description:  
 *
 *        Version:  1.0
 *        Created:  12/02/2012 20:05:55
 *       Revision:  none
 *       Compiler:  arm-none-eabi-gcc
 *
 *         Author:  José Adrian, jadriannassilva@gmail.com
 *   Organization:  UFC-Quixadá
 *
 * =====================================================================================
 */

#include	"gpio.h"
#include 	"interruption.h"
#include 	"timers.h"
#include 	"uart.h"
#include	"game.h"
#include 	"menus.h"
//#define DELAY_USE_INTERRUPT			1


/*****************************************************************************
**                INTERNAL FUNCTION PROTOTYPES
*****************************************************************************/
//void ledON(gpioMod, ucPinNumber, ucPinNumber);
//void ledOFF(gpioMod,  ucPinNumber, ucPinNumber );
int button_press(gpioMod, ucPinNumber);
void mode_led(mode);
bool tente = true;

/****************************************************************************
**				GLOBAL VARIABLES
****************************************************************************/
unsigned int opc_button1 = MODE0 , opc_button2 = MODE4, opc = MODE0, TIME = 100;

 // LEDs nos pinos 16 a 19
ucPinNumber leds[] = {16, 17, 18, 19};  

// Botões nos pinos 13 a 14 (como antes)
ucPinNumber botoes[] = {13, 12, 15, 14}; 


void disableWdt(void){
	HWREG(WDT_WSPR) = 0xAAAA;
	while((HWREG(WDT_WWPS) & (1<<4)));
	
	HWREG(WDT_WSPR) = 0x5555;
	while((HWREG(WDT_WWPS) & (1<<4)));
}

void print_frequence(unsigned int frequence){
	int num;
    int cont = 0;
    char str[5];
    while(frequence > 0){
        num = frequence%10;
        frequence = frequence/10;
        str[cont] = num+'0';
        cont++;
    }
    putString(UART0,"Frequence : ",17);
    for(int i = cont-1; i >= 0; i--)
        putCh(UART0,str[i]);
	
	putString(UART0," ms\n\r",3);
}

int verificar_botao_pressionado(ucPinNumber led_esperado, unsigned int tempo_limite) {
    HWREG(SOC_DMTIMER_7_REGS + DMTIMER_TCRR) = 0;

    int indice_led = -1;
    // Encontra o índice correspondente ao LED esperado
    for (int i = 0; i < 4; i++) {
        if (led_esperado == leds[i]) {
            indice_led = i;
            break;
        }
    }

    if (indice_led == -1) return 0; // Erro: LED não encontrado

    while (HWREG(SOC_DMTIMER_7_REGS + DMTIMER_TCRR) < tempo_limite) {
        if (GpioGetPinValue(GPIO1, botoes[indice_led])) {
            return 1; // Acertou o botão certo
        }
    }

    return 0; // Errou ou tempo esgotado
}



void ISR_Handler(void){

	/* Verify active IRQ number */
	unsigned int irq_number = HWREG(INTC_BASE+INTC_SIR_IRQ) & 0x7f;
	switch (irq_number)
	{
	case 98:
		if(HWREG(SOC_GPIO_1_REGS+GPIO_IRQSTATUS_RAW_0)&(1<<13)){
			up();
			gpioIsrHandler(GPIO1,0,13);
		}else if(HWREG(SOC_GPIO_1_REGS+GPIO_IRQSTATUS_RAW_0)&(1<<12)){
			down();
			gpioIsrHandler(GPIO1,0,12);
		}else if (HWREG(SOC_GPIO_1_REGS+GPIO_IRQSTATUS_RAW_0)&(1<<15)){
			left();
			gpioIsrHandler(GPIO1,0,15);
		}else{
			right();
			gpioIsrHandler(GPIO1,0,14);
		}
		break;
	/*outras interrupções logo aqui*/
	}
    
	/* acknowledge IRQ */
	HWREG(INTC_BASE+INTC_CONTROL) = 0x1;
}

/* 
 * ===  FUNCTION  ======================================================================
 *         Name:  main
 *  Description:  
 * =====================================================================================
 */

int main(void)
{
int count = 0;
	ucPinNumber up = 13, down = 12, left = 15, right = 14;
	Direction dir_led = OUTPUT, dir_button = INPUT;
 //ucPinNumber leds[] = {13, 12, 15, 14};  // LED pinos: UP, DOWN, LEFT, RIGHT


    int contador_led = 0;
    int pontuacao = 0;

	disableWdt();
	
	/*-----------------------------------------------------------------------------
	 *  initialize GPIO modules
	 *-----------------------------------------------------------------------------*/
	Init_module_gpio(GPIO1);
	
	/*-----------------------------------------------------------------------------
	 *  initialize TIMERS modules
	 *-----------------------------------------------------------------------------*/
	timerSetup(TIMER7);

	/*-----------------------------------------------------------------------------
	 *  Initialize interruption gpio_1_Int_A and gpio_1_int_B
	 *-----------------------------------------------------------------------------*/
	Interrupt_Setup(98); //gpio1_A interruption

#ifdef DELAY_USE_INTERRUPT
	Interrupt_Setup(95); // timers interruption on DMTIMER7
#endif
		
	/*-----------------------------------------------------------------------------
	 *  Set pin for interruption
	 *-----------------------------------------------------------------------------*/
	Pin_Interrup_Config(GPIO1,up,0); // interruption 98
	Pin_Interrup_Config(GPIO1,down,0); // interruption 98
	Pin_Interrup_Config(GPIO1,left,0); // interruption 98
	Pin_Interrup_Config(GPIO1,right,0); // interruption 98

	/*-----------------------------------------------------------------------------
	 *  Init pin function gpio INPUT/OUTPUT
	 *-----------------------------------------------------------------------------*/
	Init_pin_gpio(GPIO1,up,INPUT);
	Init_pin_gpio(GPIO1,down,INPUT);
	Init_pin_gpio(GPIO1,left,INPUT);
	Init_pin_gpio(GPIO1,right,INPUT);

 
//int contador_led = 0;
//int pontuacao = 0;

Init_module_gpio(GPIO1);
    timerSetup(TIMER7);
    Interrupt_Setup(98);
    Pin_Interrup_Config(GPIO1, 13, 0);
    Pin_Interrup_Config(GPIO1, 12, 0);
    Pin_Interrup_Config(GPIO1, 15, 0);
    Pin_Interrup_Config(GPIO1, 14, 0);

// Inicializa pinos dos LEDs como saída
for (int i = 0; i < 4; i++) {
    Init_pin_gpio(GPIO1, leds[i], OUTPUT);
    ledOFF(leds[i]); // Garante LEDs desligados
}

// Inicializa pinos dos botões como entrada
for (int i = 0; i < 4; i++) {
    Init_pin_gpio(GPIO1, botoes[i], INPUT);
}



while (1) {
    // Exibir menu
    putString(UART0, "\r\n====== MENU ======\r\n", 23);
    putString(UART0, "i - Iniciar rodada\r\n", 21);
    putString(UART0, "s - Sair\r\n", 10);
    putString(UART0, "Escolha: ", 9);

    char escolha = getCh(UART0);
    putCh(UART0, escolha);
    putString(UART0, "\r\n", 2);

     if (escolha == 's' || escolha == 'S') {
            putString(UART0, "Saindo do jogo!\r\n", 18);
            break;
        } else if (escolha == 'i' || escolha == 'I') {
            // Simula LED "aleatório" com contador
            contador_led = (contador_led + 1) % 4;
            ucPinNumber led = leds[contador_led];

            ledON(led); // Acende LED
            HWREG(SOC_DMTIMER_7_REGS + DMTIMER_TCRR) = 0; // Zera timer

            putString(UART0, "Acerte o botao correspondente ao LED aceso!\r\n", 46);

           // int resultado = verificar_botao_pressionado(2000000); // Espera botão
            int resultado = verificar_botao_pressionado(led, 4000000);


            ledOFF(led); // Apaga LED

            if (resultado == 1) {
                pontuacao++;
                putString(UART0, "Acertou!\r\nPontuacao: ", 24);

                if (pontuacao < 10) {
                    putCh(UART0, '0' + pontuacao);
                } else {
                    putCh(UART0, '0' + pontuacao / 10);
                    putCh(UART0, '0' + pontuacao % 10);
                }

                putString(UART0, "\r\n", 2);
            } else {
                putString(UART0, "Errou! Fim da rodada.\r\n", 25);
                putString(UART0, "Pontuacao final: ", 18);

                if (pontuacao < 10) {
                    putCh(UART0, '0' + pontuacao);
                } else {
                    putCh(UART0, '0' + pontuacao / 10);
                    putCh(UART0, '0' + pontuacao % 10);
                }

                putString(UART0, "\r\nVoltando ao menu...\r\n", 25);
                pontuacao = 0;
            }
        } else {
            putString(UART0, "Opcao invalida. Tente novamente.\r\n", 34);
        }
    }

    return 0;
}