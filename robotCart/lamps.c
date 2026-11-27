/*
 * lamps.c
 *
 *  Created on: Nov 1, 2025
 *      Author: Kaare Yirviel Tietaah
 */


#include "main.h"
#include "lamps.h"

// Forward  PA6, Reverse lamp  PA7
#define SETA(pin)  (GPIOA->BSRR = (1U << (pin)))
#define CLRA(pin)  (GPIOA->BSRR = (1U << ((pin)+16)))

void lamps_config(){
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;

    GPIOA->MODER &= ~(GPIO_MODER_MODER6_1 | GPIO_MODER_MODER7_1);
    GPIOA->MODER |=  (GPIO_MODER_MODER6_0 | GPIO_MODER_MODER7_0);

    lamps_off();
}

void lamps_off(void){
    CLRA(6U); CLRA(7U);
}

void lamp_forward_on(void){
    SETA(6U); CLRA(7U);
}

void lamp_reverse_on(void){
    SETA(7U); CLRA(6U);
}
