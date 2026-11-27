/*
 * remoteMCU.c
 *
 *  Created on: Oct 28, 2025
 *      Author: Kaare Yirviel Tietaah
 */

//Importing Libraries

#include "remoteMCU.h"
#include "display.h"
#include "uart.h"
#include "keys.h"

#include "main.h"
#include "stdint.h"




//Global Variable
volatile uint8_t  e_stop = 0;


void emergency_stop_config(void)
{
    // PC13 as input with pull-up
    RCC->AHBENR |= RCC_AHBENR_GPIOCEN;
    GPIOC->MODER &= ~GPIO_MODER_MODER13;        // make input
    GPIOC->PUPDR &= ~GPIO_PUPDR_PUPDR13;        // clear
    GPIOC->PUPDR |=  GPIO_PUPDR_PUPDR13_0;      // pull-up

    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;
    SYSCFG->EXTICR[3] &= ~SYSCFG_EXTICR4_EXTI13_Msk;
    SYSCFG->EXTICR[3] |=  SYSCFG_EXTICR4_EXTI13_PC;


    EXTI->PR = EXTI_PR_PIF13;


    EXTI->FTSR |= EXTI_FTSR_FT13;
    EXTI->RTSR &= ~EXTI_RTSR_RT13;


    EXTI->IMR |= EXTI_IMR_IM13;
    NVIC_SetPriority(EXTI4_15_IRQn, 0);
    NVIC_EnableIRQ(EXTI4_15_IRQn);
    __enable_irq();
}


void EXTI4_15_IRQHandler(){
	if (EXTI->PR & EXTI_PR_PIF13){
	        e_stop = 1;
	        EXTI->PR = EXTI_PR_PIF13;
	    }

}




void delay_ms(int t_ms){
	for (int i=0; i<t_ms; i++)
		for (int j=0; j<1000;j++);
}





void menu(){
    // Welcome screen
    lcd_clear();
    lcd_gotoXY(0,0); lcd_write_string("ROBO-CART v1");
    lcd_gotoXY(0,1); lcd_write_string("Press # to start");

    while (1){
        char instruct = keypad_input();
        if (instruct == '#') break;
    }


    // Mode select
    lcd_clear();
    lcd_gotoXY(0,0); lcd_write_string("Select Mode:");
    lcd_gotoXY(0,1); lcd_write_string("#=Manual *=Self");
}


void manual_mode(){
    lcd_clear();
    lcd_gotoXY(0,0); lcd_write_string("MANUAL MODE");
    lcd_gotoXY(0,1); lcd_write_string("1/2/3/a, 0=Stop");

    while (1){
        char instruct = keypad_input();
        if (instruct == 0) continue;

        if (instruct == '#'){ // back to menu

            lcd_clear();
            lcd_gotoXY(0,0); lcd_write_string("Back to Menu");
            lcd_gotoXY(0,1); lcd_write_string("Loading...");
            delay_ms(30);

            return;
        }

        if (instruct == '0'){ // STOP

            if (command_acknowledge('S', 100)){
                buzz(); delay_ms(40); stop_buzz();

                lcd_clear();
                lcd_gotoXY(0,0); lcd_write_string("STOP sent");
                lcd_gotoXY(0,1); lcd_write_string("ACK OK");
            }

            else{
                lcd_clear();
                lcd_gotoXY(0,0); lcd_write_string("STOP sent");
                lcd_gotoXY(0,1); lcd_write_string("NO ACK");
            }

            continue;
        }

        if (instruct == '*'){
            lcd_clear();
            lcd_gotoXY(0,0); lcd_write_string("Self-Test");
            lcd_gotoXY(0,1); lcd_write_string("Starting...");

            delay_ms(30);
            self_test();

            lcd_clear();
            lcd_gotoXY(0,0); lcd_write_string("Select Mode:");
            lcd_gotoXY(0,1); lcd_write_string("#=Manual *=Self");
            continue;
        }

        //Checking keypad inputs and sending instructions
        char instruct_sent = 0;
        if      (instruct == '1') instruct_sent = 'F';
        else if (instruct == '2') instruct_sent = 'B';
        else if (instruct == '3') instruct_sent = 'L';
        else if (instruct == 'a') instruct_sent = 'R';
        else continue;



        if (command_acknowledge(instruct_sent, 100)){

            buzz(); delay_ms(20); stop_buzz();
            lcd_clear();

            lcd_gotoXY(0,0); lcd_write_string("CMD OK:");
            lcd_gotoXY(0,1);

				if      (instruct_sent=='F') lcd_write_string("Forward");
				else if (instruct_sent=='B') lcd_write_string("Reverse");
				else if (instruct_sent=='L') lcd_write_string("Left");
				else if (instruct_sent=='R') lcd_write_string("Right");
			}
			else{
				lcd_clear();
				lcd_gotoXY(0,0); lcd_write_string("CMD NO ACK");
				lcd_gotoXY(0,1); lcd_write_string("Check cable");
			}
    }
}


void self_test(void)
{
    lcd_clear();
    lcd_gotoXY(0,0); lcd_write_string("SELF-TEST");
    lcd_gotoXY(0,1); lcd_write_string("E-STOP to exit");

    const char seq[] = {'F','S','B','S','L','S','R','S','H','S'};
    const uint8_t n = sizeof(seq);

    while (1) {
        for (uint8_t i = 0; i < n; i++) {

            
            if (e_stop) {
                e_stop = 0;
                send_char('E');                  // notify cart
                (void)acknowledge_timeout(120);  

                lcd_clear();
                lcd_gotoXY(0,0); lcd_write_string("EMERGENCY!");
                lcd_gotoXY(0,1); lcd_write_string("Returning...");
                buzz(); delay_ms(200); stop_buzz();
                delay_ms(200);
                return;
            }

            command_acknowledge(seq[i], 120);

            
            for (uint16_t t = 0; t < 1000; t += 10) {
                if (e_stop) {
                    e_stop = 0;
                    send_char('E');
                    (void)acknowledge_timeout(120);
                    lcd_clear();
                    lcd_gotoXY(0,0); lcd_write_string("EMERGENCY!");
                    lcd_gotoXY(0,1); lcd_write_string("Returning...");
                    buzz(); delay_ms(200); stop_buzz();
                    delay_ms(200);
                    return;
                }
                delay_ms(10);
            }
        }
    }
}





void buzz_config(){
	RCC ->AHBENR|= RCC_AHBENR_GPIOCEN;
	GPIOC ->MODER &= ~GPIO_MODER_MODER5_0;
	GPIOC ->MODER &= ~GPIO_MODER_MODER5_1;
	GPIOC ->MODER |= GPIO_MODER_MODER5_0;
	GPIOC ->OTYPER &= ~GPIO_OTYPER_OT_5;
	GPIOC ->OSPEEDR &= ~ GPIO_OSPEEDER_OSPEEDR5;
}

void buzz(){
	delay_ms(10);
	GPIOC ->BSRR |= GPIO_BSRR_BS_5;
	}

void stop_buzz(){
	delay_ms(10);
	GPIOC ->BSRR |= GPIO_BSRR_BR_5;
	}

void heartbeat_config(){
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
    GPIOA->MODER &= ~GPIO_MODER_MODER5;
    GPIOA->MODER |=  GPIO_MODER_MODER5_0;   // PA5 output
    GPIOA->OTYPER &= ~GPIO_OTYPER_OT_5;
    GPIOA->OSPEEDR &= ~GPIO_OSPEEDER_OSPEEDR5;

}

void heartbeat_rate(){

    RCC->APB1ENR |= RCC_APB1ENR_TIM14EN;
    TIM14->PSC = 7999;
    TIM14->ARR = 199;
    TIM14->EGR = TIM_EGR_UG;
    TIM14->SR  &= ~TIM_SR_UIF;
    TIM14->DIER |= TIM_DIER_UIE;

    NVIC_SetPriority(TIM14_IRQn, 3);
    NVIC_EnableIRQ(TIM14_IRQn);
}
void heartbeat_start(){
    TIM14->SR  &= ~TIM_SR_UIF;
    TIM14->CR1 |= TIM_CR1_CEN;
}

void heartbeat_stop(){
    TIM14->CR1 &= ~TIM_CR1_CEN;
    GPIOA->BSRR|= GPIO_BSRR_BR_5;
}


void TIM14_IRQHandler(void){
    if (TIM14->SR & TIM_SR_UIF){
        TIM14->SR &= ~TIM_SR_UIF;

        static uint8_t led_on = 0;          
        if (led_on){
        	GPIOA->BSRR|= GPIO_BSRR_BR_5; 
            led_on = 0;
        }
        else {
        	GPIOA->BSRR|= GPIO_BSRR_BS_5;        
            led_on = 1;
        }
    }
}
