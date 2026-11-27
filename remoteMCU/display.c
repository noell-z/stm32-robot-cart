
/*
 * display.c
 *
 *  Created on: Oct 29, 2025
 *      Author: Kaare Yirviel Tietaah
 */

#include "main.h"
#include "stdint.h"
#include "display.h"
#include "remoteMCU.h"   


static inline void rs_low(void)  { GPIOA->BSRR = GPIO_BSRR_BR_0; }
static inline void rs_high(void) { GPIOA->BSRR = GPIO_BSRR_BS_0; }
static inline void e_low(void)   { GPIOA->BSRR = GPIO_BSRR_BR_1; }
static inline void e_high(void)  { GPIOA->BSRR = GPIO_BSRR_BS_1; }


static void lcd_put_8(uint8_t c)
{
    //D7 
    if (c & 0x80) GPIOB->BSRR = GPIO_BSRR_BS_5; else GPIOB->BSRR = GPIO_BSRR_BR_5;
      //D6
    if (c & 0x40) GPIOB->BSRR = GPIO_BSRR_BS_4; else GPIOB->BSRR = GPIO_BSRR_BR_4;
      //D5
    if (c & 0x20) GPIOB->BSRR = GPIO_BSRR_BS_10; else GPIOB->BSRR = GPIO_BSRR_BR_10;
      //D4
    if (c & 0x10) GPIOA->BSRR = GPIO_BSRR_BS_8; else GPIOA->BSRR = GPIO_BSRR_BR_8;
      //D3
    if (c & 0x08) GPIOC->BSRR = GPIO_BSRR_BS_0; else GPIOC->BSRR = GPIO_BSRR_BR_0;
      //D2
    if (c & 0x04) GPIOC->BSRR = GPIO_BSRR_BS_1; else GPIOC->BSRR = GPIO_BSRR_BR_1;
      //D1
    if (c & 0x02) GPIOB->BSRR = GPIO_BSRR_BS_0; else GPIOB->BSRR = GPIO_BSRR_BR_0;
      //D0
    if (c & 0x01) GPIOA->BSRR = GPIO_BSRR_BS_4; else GPIOA->BSRR = GPIO_BSRR_BR_4;
}

//Short enable pulse before E rising edge 
static void lcd_strobe(void)
{
    e_high();
    for (volatile int i = 0; i < 60; i++) { __NOP(); } 
    e_low();
}


static void lcd_write_command(uint8_t cmd)
{
    rs_low();           
    lcd_put_8(cmd);     
    lcd_strobe();       
    delay_ms(2);        
}

static void lcd_write_char(uint8_t data)
{
    rs_high();          
    lcd_put_8(data);    
    lcd_strobe();       
    
}



void display_config(void)
{
    
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN
                 | RCC_AHBENR_GPIOBEN
                 | RCC_AHBENR_GPIOCEN;

    
    GPIOA->MODER &= ~(GPIO_MODER_MODER0 | GPIO_MODER_MODER1 |
                      GPIO_MODER_MODER4 | GPIO_MODER_MODER8);
    GPIOA->MODER |=  (GPIO_MODER_MODER0_0 | GPIO_MODER_MODER1_0 |
                      GPIO_MODER_MODER4_0 | GPIO_MODER_MODER8_0);
    GPIOA->OTYPER &= ~(GPIO_OTYPER_OT_0 | GPIO_OTYPER_OT_1 |
                       GPIO_OTYPER_OT_4 | GPIO_OTYPER_OT_8);

    
    GPIOB->MODER &= ~(GPIO_MODER_MODER0 | GPIO_MODER_MODER4 |
                      GPIO_MODER_MODER5 | GPIO_MODER_MODER10);
    GPIOB->MODER |=  (GPIO_MODER_MODER0_0 | GPIO_MODER_MODER4_0 |
                      GPIO_MODER_MODER5_0 | GPIO_MODER_MODER10_0);
    GPIOB->OTYPER &= ~(GPIO_OTYPER_OT_0 | GPIO_OTYPER_OT_4 |
                       GPIO_OTYPER_OT_5 | GPIO_OTYPER_OT_10);

    
    GPIOC->MODER &= ~(GPIO_MODER_MODER0 | GPIO_MODER_MODER1);
    GPIOC->MODER |=  (GPIO_MODER_MODER0_0 | GPIO_MODER_MODER1_0);
    GPIOC->OTYPER &= ~(GPIO_OTYPER_OT_0 | GPIO_OTYPER_OT_1);

    
    rs_low(); e_low();
    GPIOA->BSRR = GPIO_BSRR_BR_4 | GPIO_BSRR_BR_8;
    GPIOB->BSRR = GPIO_BSRR_BR_0 | GPIO_BSRR_BR_4 | GPIO_BSRR_BR_5 | GPIO_BSRR_BR_10;
    GPIOC->BSRR = GPIO_BSRR_BR_0 | GPIO_BSRR_BR_1;

    
    lcd_init();
    lcd_clear();
}

void lcd_init(void)
{
    
    delay_ms(50);            

    lcd_write_command(0x38); //  8-bit, 2-line
    delay_ms(5);

    lcd_write_command(0x08); // Display OFF
    delay_ms(2);

    lcd_write_command(0x01); // Clear display 
    delay_ms(2);

    lcd_write_command(0x06); // Entry mode: increment, no shift
    delay_ms(2);

    lcd_write_command(0x0C); // Display ON, cursor OFF, blink OFF
    delay_ms(2);
}

void lcd_clear(void)
{
    lcd_write_command(0x01); // Clear
    delay_ms(2);
    lcd_write_command(0x02); // Return home
    delay_ms(2);
}

void lcd_gotoXY(unsigned char column, unsigned char row)
{
    if (row == 0)      lcd_write_command(0x80 + (column & 0x0F));
    else lcd_write_command(0xC0 + (column & 0x0F));
}

void lcd_write_string(char *s)
{
    while (*s) {
        lcd_write_char((uint8_t)*s++);
    }
}




