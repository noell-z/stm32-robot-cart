/*
 * keys.c
 *
 *  Created on: Oct 29, 2025
 *      Author: Kaare Yirviel Tietaah
 */

#include "main.h"
#include "stdint.h"
#include "keys.h"
#include "remoteMCU.h"

#define KEYPAD_MODULE
#ifdef KEYPAD_MODULE
//OUTPUTS
	//ROW1

void config_pA6(){
				RCC ->AHBENR|= RCC_AHBENR_GPIOAEN;
				GPIOA ->MODER &= ~GPIO_MODER_MODER6_0;
				GPIOA ->MODER &= ~GPIO_MODER_MODER6_1;
				GPIOA ->MODER |= GPIO_MODER_MODER6_0;
				GPIOA ->OTYPER &= ~GPIO_OTYPER_OT_6;
				GPIOA ->OSPEEDR &= ~ GPIO_OSPEEDER_OSPEEDR6;
	}

	//ROW2
	void config_pA7(){
				RCC ->AHBENR|= RCC_AHBENR_GPIOAEN;
				GPIOA ->MODER &= ~GPIO_MODER_MODER7_0;
				GPIOA ->MODER &= ~GPIO_MODER_MODER7_1;
				GPIOA ->MODER |= GPIO_MODER_MODER7_0;
				GPIOA ->OTYPER &= ~GPIO_OTYPER_OT_7;
				GPIOA ->OSPEEDR &= ~ GPIO_OSPEEDER_OSPEEDR7;
	}
	//ROW3
	void config_pB6(){
				RCC ->AHBENR|= RCC_AHBENR_GPIOBEN;
				GPIOB ->MODER &= ~GPIO_MODER_MODER6_0;
				GPIOB ->MODER &= ~GPIO_MODER_MODER6_1;
				GPIOB ->MODER |= GPIO_MODER_MODER6_0;
				GPIOB ->OTYPER &= ~GPIO_OTYPER_OT_6;
				GPIOB ->OSPEEDR &= ~ GPIO_OSPEEDER_OSPEEDR6;
	}
	//ROW4
	void config_pC7(){
				RCC ->AHBENR|= RCC_AHBENR_GPIOCEN;
				GPIOC ->MODER &= ~GPIO_MODER_MODER7_0;
				GPIOC ->MODER &= ~GPIO_MODER_MODER7_1;
				GPIOC ->MODER |= GPIO_MODER_MODER7_0;
				GPIOC ->OTYPER &= ~GPIO_OTYPER_OT_7;
				GPIOC ->OSPEEDR &= ~ GPIO_OSPEEDER_OSPEEDR7;
	}
	//INPUTS
	//COL 1

	void config_pC2(){
			RCC -> AHBENR |= RCC_AHBENR_GPIOCEN;
			GPIOC -> MODER &= ~ GPIO_MODER_MODER2;	//clearing
			GPIOC -> MODER &= ~ GPIO_MODER_MODER2;	//making it an input
			GPIOC -> PUPDR |= GPIO_PUPDR_PUPDR2_1;
			GPIOC -> PUPDR &= ~ GPIO_PUPDR_PUPDR2_0;
	}
	//COL2
	void config_pC4(){
			RCC -> AHBENR |= RCC_AHBENR_GPIOCEN;
			GPIOC -> MODER &= ~ GPIO_MODER_MODER4;	//clearing
			GPIOC -> MODER &= ~ GPIO_MODER_MODER4;	//making it an input
			GPIOC -> PUPDR |= GPIO_PUPDR_PUPDR4_1;
			GPIOC -> PUPDR &= ~ GPIO_PUPDR_PUPDR4_0;
	}
	//COL3
	void config_pB8(){
			RCC -> AHBENR |= RCC_AHBENR_GPIOBEN;
			GPIOB -> MODER &= ~ GPIO_MODER_MODER8;	//clearing
			GPIOB -> MODER &= ~ GPIO_MODER_MODER8;	//making it an input
			GPIOB -> PUPDR |= GPIO_PUPDR_PUPDR8_1;
			GPIOB -> PUPDR &= ~ GPIO_PUPDR_PUPDR8_0;
	}
	//COL4
	void config_pB9(){
			RCC -> AHBENR |= RCC_AHBENR_GPIOBEN;
			GPIOB -> MODER &= ~ GPIO_MODER_MODER9;	//clearing
			GPIOB -> MODER &= ~ GPIO_MODER_MODER9;	//making it an input
			GPIOB -> PUPDR |= GPIO_PUPDR_PUPDR9_1;
			GPIOB -> PUPDR &= ~ GPIO_PUPDR_PUPDR9_0;
	}

void keypad_config(){
	config_pA6();
	config_pA7();
	config_pB6();
	config_pC7();


	//INPUTS
	config_pC2();
	config_pC4();
	config_pB8();
	config_pB9();
}

char keypad_input(){

			//A6 A7 B6 C7 OUTPUTS //b3, C4,B8,B9 INPUTS

			//setting row1
			GPIOA ->BSRR |= GPIO_BSRR_BS_6;
			GPIOA ->BSRR |= GPIO_BSRR_BR_7;
			GPIOB ->BSRR |= GPIO_BSRR_BR_6;
			GPIOC ->BSRR |= GPIO_BSRR_BR_7;
			delay_ms(10);

				if(GPIOC -> IDR & GPIO_IDR_2){
					delay_ms(20);return '1';
				}
				else if(GPIOC-> IDR & GPIO_IDR_4){
					delay_ms(20);return '2';
				}

				else if(GPIOB -> IDR & GPIO_IDR_8){
					delay_ms(20);return '3';
							}

				else if(GPIOB -> IDR & GPIO_IDR_9){
					delay_ms(20);
					return 'a';//a
							}
			GPIOA ->BSRR |= GPIO_BSRR_BR_6;
			delay_ms(10);


		//setting row2
			GPIOA ->BSRR |= GPIO_BSRR_BR_6;
			GPIOA ->BSRR |= GPIO_BSRR_BS_7;
			GPIOB ->BSRR |= GPIO_BSRR_BR_6;
			GPIOC ->BSRR |= GPIO_BSRR_BR_7;
			delay_ms(10);

			if(GPIOC -> IDR & GPIO_IDR_2){
				delay_ms(20);return '4';
			}
			else if(GPIOC-> IDR & GPIO_IDR_4){
				delay_ms(20);return '5';
			}

			else if(GPIOB -> IDR & GPIO_IDR_8){
				delay_ms(20);return '6';
						}

			else if(GPIOB -> IDR & GPIO_IDR_9){
				delay_ms(20);
				return 'b';//b
						}
			GPIOA ->BSRR |= GPIO_BSRR_BR_7;
			delay_ms(10);


			//setting row3
			GPIOA ->BSRR |= GPIO_BSRR_BR_6;
			GPIOA ->BSRR |= GPIO_BSRR_BR_7;
			GPIOB ->BSRR |= GPIO_BSRR_BS_6;
			GPIOC ->BSRR |= GPIO_BSRR_BR_7;
			delay_ms(10);
			if(GPIOC -> IDR & GPIO_IDR_2){
				delay_ms(20);
				return '7';
			}
			else if(GPIOC-> IDR & GPIO_IDR_4){
				delay_ms(20);
				return '8';
			}

			else if(GPIOB -> IDR & GPIO_IDR_8){
				delay_ms(20);
				return '9';
						}

			else if(GPIOB -> IDR & GPIO_IDR_9){
				delay_ms(20);
				return 'c';//c
						}
			GPIOB ->BSRR |= GPIO_BSRR_BR_6;

			delay_ms(10);


			//setting row4

			GPIOA ->BSRR |= GPIO_BSRR_BR_6;
			GPIOA ->BSRR |= GPIO_BSRR_BR_7;
			GPIOB ->BSRR |= GPIO_BSRR_BR_6;
			GPIOC ->BSRR |= GPIO_BSRR_BS_7;
			delay_ms(10);
			if(GPIOC -> IDR & GPIO_IDR_2){
				delay_ms(20);
				return '*';//star
			}
			else if(GPIOC-> IDR & GPIO_IDR_4){
				return '0';
			}

			else if(GPIOB -> IDR & GPIO_IDR_8){
				delay_ms(20);
				return '#'; //hash-tag
						}

			else if(GPIOB -> IDR & GPIO_IDR_9){
				delay_ms(20);
				return 'd';//d
						}
			GPIOC ->BSRR |= GPIO_BSRR_BR_7;

			delay_ms(10);

		return 0;     // no key pressed this scan
		}


#endif
