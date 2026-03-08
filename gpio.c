#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

#include "gpio.h"

#define DEFINE_PIN(letter, bit_num) \
    { &PORT##letter, &DDR##letter, bit_num }

typedef struct {
    volatile uint8_t *port;
    volatile uint8_t *ddr;
    uint8_t bit_num;
} gpio_pin_t;

const gpio_pin_t pin_map[] = {
    [LCD_PIN_RS] = DEFINE_PIN(B, PORTB4),
    [LCD_PIN_E ] = DEFINE_PIN(B, PORTB3),
    [LCD_PIN_D3] = DEFINE_PIN(D, PORTD5),
    [LCD_PIN_D4] = DEFINE_PIN(D, PORTD4),
    [LCD_PIN_D5] = DEFINE_PIN(D, PORTD3),
    [LCD_PIN_D6] = DEFINE_PIN(D, PORTD2)
};

void gpio_set_pin(uint8_t pin, pin_state_t state)
{
    *pin_map[pin].port &= ~(1 << pin_map[pin].bit_num );
    *pin_map[pin].port |= (state << pin_map[pin].bit_num);
}

void gpio_set_bus(uint8_t nibble)
{
    gpio_set_pin(LCD_PIN_D3 , (( nibble >> 0 ) & 1));
    gpio_set_pin(LCD_PIN_D4 , (( nibble >> 1 ) & 1));
    gpio_set_pin(LCD_PIN_D5 , (( nibble >> 2 ) & 1));
    gpio_set_pin(LCD_PIN_D6 , (( nibble >> 3 ) & 1));
}

void delay_us(uint32_t us)
{
    _delay_us(us);
}

void delay_ms(uint32_t ms)
{
    _delay_ms(ms);
}
