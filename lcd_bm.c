#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

#include "lcd.h"
#include "gpio.h"

int main(void)
{
	gpio_setup(&(lcd_cfg_t){
		.rs = {&PORTB, 4},
		.e  = {&PORTB, 3},
		.d3 = {&PORTD, 5},
		.d4 = {&PORTD, 4},
		.d5 = {&PORTD, 3},
		.d6 = {&PORTD, 2},
	});

	lcd_init();
	lcd_print("ALE and MElVIN what about that");
}
