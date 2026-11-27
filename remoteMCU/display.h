/*
 * display.h
 *
 *  Created on: Oct 29, 2025
 *      Author: Kaare Yirviel Tietaah
 */

#ifndef SRC_DISPLAY_H_
#define SRC_DISPLAY_H_

#define CURSOR_INCREMENT_MODE		(0x06)        	//Increment mode for the cursor
#define DISPLAYON_CURSOR_OFF 		(0x0C)        	//The display on, the cursor off
#define	EIGHT_BIT_DATA				(0x38)        	//An 8-bit data bus, two-line display
#define CLEAR_MEMORY				(0x01)			//clear screen
#define RESET_TO_HOME				(0x02)


//function summary

void lcd_write_string(char *s);
void display_config(void);
void lcd_init (void);
void lcd_clear(void);
void lcd_gotoXY(unsigned char column, unsigned char row);









#endif /* SRC_DISPLAY_H_ */
