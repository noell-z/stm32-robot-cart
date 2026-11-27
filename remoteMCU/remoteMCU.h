/*
 * remoteMCU.h
 *
 *  Created on: Oct 28, 2025
 *      Author: Kaare Yirviel Tietaah
 */

#ifndef SRC_REMOTEMCU_H_
#define SRC_REMOTEMCU_H_
#include "stdint.h"

void menu();
void manual_mode();
void self_test();


void delay_ms();

void buzz_config();
void buzz();
void stop_buzz();

void heartbeat_config();
void heartbeat_rate();
void heartbeat_start();
void heartbeat_stop();

//emergency stop

extern volatile uint8_t e_stop;
void emergency_stop_config();
void EXTI4_15_IRQHandler();


#endif /* SRC_REMOTEMCU_H_ */
