/*
 * uart.c
 *
 *  Created on: Nov 1, 2025
 *      Author: Kaare Yirviel Tietaah
 */


#include "main.h"
#include "stdint.h"
#include "uart.h"

void uart_config(void)
{
    
    RCC->AHBENR  |= RCC_AHBENR_GPIOAEN;

    
    GPIOA->MODER  &= ~GPIO_MODER_MODER9_0;
    GPIOA->MODER  |=  GPIO_MODER_MODER9_1;
    GPIOA->AFR[1] &= ~GPIO_AFRH_AFSEL9_Msk;
    GPIOA->AFR[1] |=  (1U << GPIO_AFRH_AFSEL9_Pos);

   
    GPIOA->MODER  &= ~GPIO_MODER_MODER10_0;
    GPIOA->MODER  |=  GPIO_MODER_MODER10_1;
    GPIOA->AFR[1] &= ~GPIO_AFRH_AFSEL10_Msk;
    GPIOA->AFR[1] |=  (1U << GPIO_AFRH_AFSEL10_Pos);

    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;

    USART1->CR1 &= ~USART_CR1_UE;

    
    USART1->BRR  = 0x341;
    USART1->CR1 &= ~USART_CR1_M;
    USART1->CR1 &= ~USART_CR1_PCE;
    USART1->CR2 &= ~USART_CR2_STOP;

    USART1->CR1 |= USART_CR1_TE | USART_CR1_RE;
    USART1->CR1 |= USART_CR1_UE;
}

void send_char(char c)
{
    while ((USART1->ISR & USART_ISR_TXE) == 0) { /* wait */ }
    USART1->TDR = (uint8_t)c;
}

char receive_char(void)
{
    while ((USART1->ISR & USART_ISR_RXNE) == 0) { /* wait */ }
    return (char)(USART1->RDR & 0xFF);
}
