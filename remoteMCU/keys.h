/*
 * keys.h
 *
 *  Created on: Oct 29, 2025
 *      Author: Kaare Yirviel Tietaah
 */

#ifndef SRC_KEYS_H_
#define SRC_KEYS_H_
//keypad
//OUTPUTS
void config_pA6();
void config_pA7();
void config_pB6();
void config_pC7();

//INPUTS
void config_pC2();
void config_pC4();
void config_pB8();
void config_pB9();
void keypad_config();

char keypad_input();


#endif /* SRC_KEYS_H_ */
