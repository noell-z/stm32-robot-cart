/*
 * heartbeat.c
 *
 *  Created on: Nov 1, 2025
 *      Author: Kaare Yirviel Tietaah
 */

#include "main.h"
#include "heartbeat.h"

// On-board LED PA5
#define LED_ON()   (GPIOA->BSRR = GPIO_BSRR_BS_5)
#define LED_OFF()  (GPIOA->BSRR = GPIO_BSRR_BR_5)

void heartbeat_init(void)
{
    // PA5 output
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
    GPIOA->MODER &= ~GPIO_MODER_MODER5_1;
    GPIOA->MODER |=  GPIO_MODER_MODER5_0;
    LED_OFF();

    // TIM14: 100 ms
    RCC->APB1ENR |= RCC_APB1ENR_TIM14EN;
    TIM14->CR1 &= ~TIM_CR1_CEN;
    TIM14->PSC  = 7999;   
    TIM14->ARR  = 99;     
    TIM14->EGR  = TIM_EGR_UG;
    TIM14->SR  &= ~TIM_SR_UIF;
    TIM14->DIER |= TIM_DIER_UIE;

    NVIC_SetPriority(TIM14_IRQn, 3);
    NVIC_EnableIRQ(TIM14_IRQn);
    __enable_irq();

    TIM14->CR1 |= TIM_CR1_CEN;
}

void TIM14_IRQHandler(void)
{
    if (TIM14->SR & TIM_SR_UIF)
    {
        static uint8_t step = 0;
        
        switch (step)
        {
            case 0:  LED_ON();  break;
            case 1:  LED_OFF(); break;
            case 2:  LED_ON();  break;
            case 3:  LED_OFF(); break;
            case 4:  LED_ON();  break;
            case 5:
            case 6:
            case 7:  LED_OFF(); break;  
            case 8:  LED_ON();  break;
            case 9:  LED_OFF(); break;
            case 10: LED_ON();  break;
            case 11:
            case 12:
            case 13:
            case 14: LED_OFF(); break;  
        }
        step = (step + 1) % 15;
        TIM14->SR &= ~TIM_SR_UIF;
    }
}

