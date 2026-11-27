/*
 * robotCart.c
 *
 *  Created on: Nov 1, 2025
 *      Author: Kaare Yirviel Tietaah
 */



#include "main.h"
#include "stdint.h"
#include "robotCart.h"


void delay_ms(int t_ms){
    for (int i = 0; i < t_ms; i++){
        for (int j = 0; j < 1000; j++){
            __NOP();
        }
    }
}


#define BUZZ_SET() (GPIOC->BSRR = GPIO_BSRR_BS_5)   // ON
#define BUZZ_CLR() (GPIOC->BSRR = GPIO_BSRR_BR_5)   // OFF

void buzz_config(void)
{
    RCC->AHBENR |= RCC_AHBENR_GPIOCEN;

    GPIOC->MODER  &= ~GPIO_MODER_MODER5;
    GPIOC->MODER  |=  GPIO_MODER_MODER5_0;      // output
    GPIOC->OTYPER &= ~GPIO_OTYPER_OT_5;         // push-pull
    GPIOC->OSPEEDR &= ~GPIO_OSPEEDER_OSPEEDR5;  // low speed
    GPIOC->PUPDR  &= ~GPIO_PUPDR_PUPDR5;        // no pull

    BUZZ_CLR();
}

void buzz_on(void)  { BUZZ_SET(); }
void buzz_off(void) { BUZZ_CLR(); }


static volatile uint8_t reverse_beep_enable = 0;
static volatile uint8_t rb_slot = 0;  

void reverse_beeper_init(void)
{
    // 100 ms tick 
    RCC->APB2ENR |= RCC_APB2ENR_TIM17EN;
    TIM17->PSC = 7999;
    TIM17->ARR = 99;
    TIM17->EGR = TIM_EGR_UG;
    TIM17->SR  &= ~TIM_SR_UIF;
    TIM17->DIER |= TIM_DIER_UIE;

    NVIC_SetPriority(TIM17_IRQn, 2);
    NVIC_EnableIRQ(TIM17_IRQn);
}

void reverse_beeper_start(void)
{
    reverse_beep_enable = 1;
    rb_slot = 0;           // start cycle 
    TIM17->SR  &= ~TIM_SR_UIF;
    TIM17->CR1 |= TIM_CR1_CEN;
}

void reverse_beeper_stop(void)
{
    reverse_beep_enable = 0;
    BUZZ_CLR();
    
}

void TIM17_IRQHandler(void)
{
    if (TIM17->SR & TIM_SR_UIF){
        TIM17->SR &= ~TIM_SR_UIF;

        if (!reverse_beep_enable){
            rb_slot = 0;
            BUZZ_CLR();
            return;
        }

        
        if (rb_slot == 0) BUZZ_SET();
        else              BUZZ_CLR();

        rb_slot++;
        if (rb_slot >= 5) rb_slot = 0;
    }
}

