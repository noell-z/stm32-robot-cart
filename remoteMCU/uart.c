/*
 * uart.c
 *
 *  Created on: Oct 29, 2025
 *      Author: Kaare Yirviel Tietaah
 */

#include "main.h"
#include "stdint.h"
#include "uart.h"
#include "keys.h"
#include "remoteMCU.h"



#define UART_REMOTE
#ifdef UART_REMOTE
void uart_config(){
		RCC->AHBENR |= RCC_AHBENR_GPIOAEN;

		GPIOA->MODER&= ~GPIO_MODER_MODER9_0;
		GPIOA->MODER|= GPIO_MODER_MODER9_1;
		GPIOA->AFR[1] &= ~GPIO_AFRH_AFSEL9_Msk;			
		GPIOA->AFR[1] |= (1<< GPIO_AFRH_AFSEL9_Pos);

		GPIOA->MODER&= ~GPIO_MODER_MODER10_0;
		GPIOA->MODER|= GPIO_MODER_MODER10_1;
		GPIOA->AFR[1] &= ~GPIO_AFRH_AFSEL10_Msk;			
		GPIOA->AFR[1] |= (1<< GPIO_AFRH_AFSEL10_Pos);

		
		//turn on the UART clock
		RCC->APB2ENR |= RCC_APB2ENR_USART1EN;

		//disabling UART
		USART1->CR1 &=~USART_CR1_UE;  //enable UART

		//set baud rate 9600
		int USARTDIV=0x341; //8000000/(9600);		
		USART1->BRR=USARTDIV;
		//set 8 bit
		USART1->CR1 &=~USART_CR1_M; 
		//No parity
		USART1->CR1 &=~USART_CR1_PCE;	
		//1 stop bit
		USART1->CR2 &=~USART_CR2_STOP;	

		//enable transmitter
		USART1->CR1 |=USART_CR1_TE;	//enable transmitter
		USART1->CR1 |=USART_CR1_RE; //enable receiver
		USART1->CR1 |=USART_CR1_UE;  //enable UART

}

void send_char(char c){
	
	while (!(USART1->ISR & USART_ISR_TXE)){}  //wait while not empty
	USART1->TDR = (0xFF & c);	
}

char receive_char(void){
    // wait until a byte is received
    while ((USART1->ISR & USART_ISR_RXNE) == 0) { /* poll */ }

    // read the byte; reading RDR clears RXNE 
    uint8_t b = (uint8_t)USART1->RDR;

    return (char)b;
}


uint8_t acknowledge_timeout(uint16_t time_ms){
    while (time_ms > 0) {
        if (USART1->ISR & USART_ISR_RXNE) {
            char instruct = (char)(USART1->RDR & 0xFF);
            if (instruct == 'A') return 1; // ignore other bytes, keep waiting
        }
        delay_ms(1);
        time_ms--;
    }
    return 0;
}



uint8_t command_acknowledge(char cmd, uint16_t time_ms){
    send_char(cmd);
    return acknowledge_timeout(time_ms);
}
#endif

