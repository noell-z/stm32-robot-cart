
#include "remoteMCU.h"
#include "main.h"
#include "display.h"
#include "uart.h"
#include "keys.h"


int main(){



    display_config();

    keypad_config();

    uart_config();

    buzz_config();

    heartbeat_config();
    heartbeat_rate();
    heartbeat_start();
    emergency_stop_config();
    __enable_irq();



    menu();

    while (1){

        char instruct = keypad_input();
        if (instruct== '#'){
            manual_mode();
            menu();
        }

        else if (instruct == '*'){
            self_test();
            menu();
        }

        if (e_stop) {
                    
                    e_stop = 0;
                    send_char('E');
                    (void)acknowledge_timeout(120);

                    lcd_clear();
                    lcd_gotoXY(0,0); lcd_write_string("EMERGENCY!");
                    lcd_gotoXY(0,1); lcd_write_string("Returning...");

                    buzz(); delay_ms(3000); stop_buzz();
                }
    }
}
