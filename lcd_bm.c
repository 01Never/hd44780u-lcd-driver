#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

#include "lcd_mc.h"

void setbits( int letter, int hl ) {	
	PORTD = 0;

	if( hl == 0 ){
		PORTD |= ( ( ( letter >> 0 ) & 1 ) << PORTD5 );
		PORTD |= ( ( ( letter >> 1 ) & 1 ) << PORTD4 );
		PORTD |= ( ( ( letter >> 2 ) & 1 ) << PORTD3 );
		PORTD |= ( ( ( letter >> 3 ) & 1 ) << PORTD2 );
	}
	else{	
		PORTD |= ( ( ( letter >> 4 ) & 1 ) << PORTD5 );
		PORTD |= ( ( ( letter >> 5 ) & 1 ) << PORTD4 );
		PORTD |= ( ( ( letter >> 6 ) & 1 ) << PORTD3 );
		PORTD |= ( ( ( letter >> 7 ) & 1 ) << PORTD2 );
	}
}

void sendbits()
{
	PORTB |= (1 << PORTB3);
    _delay_us(1);
	PORTB &= ~(1 << PORTB3);
    _delay_us(150);
}

void lcd_print( char* letter, int len)
{
    PORTB |= (1 << PORTB4);
	for( int i = 0; i < len; i++){
		setbits( letter[i], 1 );
		sendbits();

		setbits( letter[i], 0 );
		sendbits();
	}
}	

void lcd_init() 
{
    PORTD = 0;
	DDRD |= (1 << DDD2);
	DDRD |= (1 << DDD3);
	DDRD |= (1 << DDD4);
	DDRD |= (1 << DDD5);

    PORTB = 0;
	DDRB |= (1 << DDB4); //RS
	DDRB |= (1 << DDB3); //E
    
    _delay_us(50);

    //Force 8bit mode 3x to sync LCD
	setbits( 12, 0 );
	sendbits();
    _delay_ms(5);
	PORTB = 0;
	setbits( 12, 0 );
	sendbits();
	PORTB = 0;
	setbits(12, 0 );
	sendbits();

    //Init Sequence. 4 bit mode
	PORTB = 0;
	setbits(2, 0 );
	sendbits();
	setbits( 0,0 );
    _delay_ms(1);
	sendbits();
	setbits(1, 0 );
	sendbits();
	setbits( 0, 0 );
	sendbits();
	setbits(2,0 );
	sendbits();
	setbits( 0, 0 );
	sendbits();
	setbits(12, 0 );
	sendbits();
    _delay_ms(2);

}

int main() 
{
	char msg[] = "Ale+Melly=Nabi";
    
    lcd_init();
	PORTB |= (1 << PORTB4);
	lcd_print(msg, 3);

}
