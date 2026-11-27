/*
 * motor.c
 *
 *  Created on: Nov 1, 2025
 *      Author: Kaare Yirviel Tietaah
 */


#include "main.h"
#include "motors.h"


// Front Left  : PB1  (A) , PB15 (B)
// Front Right : PB14 (A) , PB13 (B)
// Back Left   : PC10 (A) , PC12 (B)
// Back Right  : PC11 (A) , PB7  (B)

static inline void setB(uint32_t pin){ GPIOB->BSRR = (1U << pin); }
static inline void clrB(uint32_t pin){ GPIOB->BSRR = (1U << (pin+16)); }
static inline void setC(uint32_t pin){ GPIOC->BSRR = (1U << pin); }
static inline void clrC(uint32_t pin){ GPIOC->BSRR = (1U << (pin+16)); }

void move_config(void)
{
    // Enable clocks
    RCC->AHBENR |= RCC_AHBENR_GPIOBEN | RCC_AHBENR_GPIOCEN;

    //output config
    // PB1, PB15, PB14, PB13, PB7
    GPIOB->MODER &= ~(GPIO_MODER_MODER1_1  | GPIO_MODER_MODER15_1 |
                      GPIO_MODER_MODER14_1 | GPIO_MODER_MODER13_1 |
                      GPIO_MODER_MODER7_1);
    GPIOB->MODER |=  (GPIO_MODER_MODER1_0  | GPIO_MODER_MODER15_0 |
                      GPIO_MODER_MODER14_0 | GPIO_MODER_MODER13_0 |
                      GPIO_MODER_MODER7_0);

    // PC10, PC12, PC11
    GPIOC->MODER &= ~(GPIO_MODER_MODER10_1 | GPIO_MODER_MODER12_1 |
                      GPIO_MODER_MODER11_1);
    GPIOC->MODER |=  (GPIO_MODER_MODER10_0 | GPIO_MODER_MODER12_0 |
                      GPIO_MODER_MODER11_0);

    stop();
}

void forward(void)
{
    // LF: PB1=1, PB15=0
    setB(1);  clrB(15);
    // LB: PC10=1, PC12=0
    setC(10); clrC(12);
    // RF: PB14=1, PB13=0
    setB(14); clrB(13);
    // RB: PC11=1, PB7=0
    setC(11); clrB(7);
}

void backward(void)
{
    // LF: PB1=0, PB15=1
    clrB(1);  setB(15);
    // LB: PC10=0, PC12=1
    clrC(10); setC(12);
    // RF: PB14=0, PB13=1
    clrB(14); setB(13);
    // RB: PC11=0, PB7=1
    clrC(11); setB(7);
}

void right(void)
{
    
    setB(1);  clrB(15); // LF on
    setC(10); clrC(12); // LB on
    clrB(14); clrB(13); // RF off
    clrC(11); clrB(7);  // RB off
}

void left(void)
{
    
    clrB(1);  clrB(15); // LF off
    clrC(10); clrC(12); // LB off
    setB(14); clrB(13); // RF on
    setC(11); clrB(7);  // RB on
}

void spin_axis(void)
{
    
    setB(1);  clrB(15); // LF forward
    setC(10); clrC(12); // LB forward
    clrB(14); setB(13); // RF backward
    clrC(11); setB(7);  // RB backward
}

void stop(void)
{
   //all off
    clrB(1);  clrB(15);
    clrB(14); clrB(13);
    clrC(10); clrC(12);
    clrC(11); clrB(7);
}
