#include "main.h"
#include "stdint.h"

#include "uart.h"
#include "motors.h"
#include "lamps.h"
#include "robotCart.h"
#include "heartbeat.h"
#include "disp.h"

int main(void){

    uart_config();
    move_config();
    lamps_config();
    buzz_config();
    reverse_beeper_init();
    heartbeat_init();
    display_config();
    stop();
    lamps_off();

    static uint8_t emergency = 0;

    while (1) {
        char instruct = receive_char();


        if (emergency) {
            if (instruct == 'S') {
                send_char('A');
                stop();
                lamps_off();
                emergency = 0;
                lcd_clear();
                lcd_gotoXY(0,0); lcd_write_string("MODE:");
                lcd_gotoXY(0,1); lcd_write_string("STOP");
            }
            else if (instruct == 'E') {

                send_char('A');

            }
            else {   }
            continue;
        }

        switch (instruct)
        {
            case 'F':
                send_char('A');
                lamp_forward_on();
                lcd_clear();
                lcd_gotoXY(0,0); lcd_write_string("MODE:");
                lcd_gotoXY(0,1); lcd_write_string("FORWARD");
                reverse_beeper_stop();
                forward();
                break;

            case 'B':
                send_char('A');
                lamp_reverse_on();
                lcd_clear();
                lcd_gotoXY(0,0); lcd_write_string("MODE:");
                lcd_gotoXY(0,1); lcd_write_string("REVERSE");
                reverse_beeper_start();
                backward();
                break;

            case 'L':
                send_char('A');
                lamps_off();
                lcd_clear();
                lcd_gotoXY(0,0); lcd_write_string("MODE:");
                lcd_gotoXY(0,1); lcd_write_string("LEFT");
                reverse_beeper_stop();
                left();
                break;

            case 'R':
                send_char('A');
                lamps_off();
                lcd_clear();
                lcd_gotoXY(0,0); lcd_write_string("MODE:");
                lcd_gotoXY(0,1); lcd_write_string("RIGHT");
                reverse_beeper_stop();
                right();
                break;

            case 'S':
                send_char('A');
                lamps_off();
                lcd_clear();
                lcd_gotoXY(0,0); lcd_write_string("MODE:");
                lcd_gotoXY(0,1); lcd_write_string("STOP");
                reverse_beeper_stop();
                stop();
                break;

            case 'H':
                send_char('A');
                lcd_clear();
                lcd_gotoXY(0,0); lcd_write_string("MODE:");
                lcd_gotoXY(0,1); lcd_write_string("HORN");
                reverse_beeper_stop();
                buzz_on(); delay_ms(120); buzz_off();
                break;

            case 'E':
                send_char('A');
                stop();
                lamps_off();
                emergency = 1;
                lcd_clear();
                lcd_gotoXY(0,0); lcd_write_string("MODE:");
                lcd_gotoXY(0,1); lcd_write_string("E-STOP");
                reverse_beeper_stop();
                buzz_on();  delay_ms(800);  buzz_off();
                break;

            default:

                break;
        }
    }
}
