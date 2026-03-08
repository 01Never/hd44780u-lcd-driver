#ifndef GPIO_H
#define GPIO_H

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <stdint.h>

/**
 * Layer 1: GPIO / Pin Control
 *
 * Raw pin manipulation. Knows nothing about the LCD —
 * just drives pins HIGH or LOW and provides timing.
 */

typedef enum {
    PIN_LOW  = 0,
    PIN_HIGH = 1
} pin_state_t;

enum gpio_pin {
    LCD_PIN_RS, 
    LCD_PIN_E,
    LCD_PIN_D3,
    LCD_PIN_D4,
    LCD_PIN_D5,
    LCD_PIN_D6
};

/**
 * Drive a single GPIO pin HIGH or LOW.
 */
void gpio_set_pin(uint8_t pin, pin_state_t state);

/**
 * Write a 4-bit nibble to the data bus (D4–D7).
 * Only the lower 4 bits of 'nibble' are used.
 */
void gpio_set_bus(uint8_t nibble);

/**
 * Busy-wait delay in milliseconds.
 */
void delay_ms(uint32_t ms);

/**
 * Busy-wait delay in microseconds.
 */
void delay_us(uint32_t us);

#endif /* GPIO_H */
