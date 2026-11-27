/*
 * robotCart.h
 *
 *  Created on: Nov 1, 2025
 *      Author: Kaare Yirviel Tietaah
 */

#ifndef SRC_ROBOTCART_H_
#define SRC_ROBOTCART_H_



#include "stdint.h"

void ms_config(void);
void delay_ms();

void buzz_config(void);
void buzz_on(void);
void buzz_off(void);

void reverse_beeper_init(void);
void reverse_beeper_start(void);
void reverse_beeper_stop(void);



#endif /* SRC_ROBOTCART_H_ */
