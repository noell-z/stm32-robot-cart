/*
 * uart.h
 *
 *  Created on: Oct 29, 2025
 *      Author: Kaare Yirviel Tietaah
 */

#ifndef SRC_UART_H_
#define SRC_UART_H_


void uart_config();
uint8_t acknowledge_timeout(uint16_t time_ms);
uint8_t command_acknowledge(char cmd, uint16_t time_ms);
void send_char(char c);
char receive_char(void);


#endif /* SRC_UART_H_ */
