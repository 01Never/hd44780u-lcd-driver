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
    LCD_PIN_D6,
    GPIO_PIN_COUNT  /* total number of pins — must stay last */
};

/** Single pin descriptor passed by the user at setup time. */
typedef struct {
    volatile uint8_t *port;  /* e.g. &PORTB */
    uint8_t           bit;   /* e.g. 4      */
} gpio_pin_cfg_t;

/** Full LCD wiring configuration supplied by the user. */
typedef struct {
    gpio_pin_cfg_t rs;
    gpio_pin_cfg_t e;
    gpio_pin_cfg_t d3;
    gpio_pin_cfg_t d4;
    gpio_pin_cfg_t d5;
    gpio_pin_cfg_t d6;
} lcd_cfg_t;

/**
 * Store the user's pin mapping and configure all LCD pins as outputs.
 * Must be called before lcd_init() or any other gpio_/lcd_ function.
 *
 * Example:
 *   gpio_setup(&(lcd_cfg_t){
 *       .rs = {&PORTB, 4},
 *       .e  = {&PORTB, 3},
 *       .d3 = {&PORTD, 5},
 *       .d4 = {&PORTD, 4},
 *       .d5 = {&PORTD, 3},
 *       .d6 = {&PORTD, 2},
 *   });
 */
void gpio_setup(const lcd_cfg_t *cfg);

/**
 * Drive a single GPIO pin HIGH or LOW.
 */
void gpio_set_pin(uint8_t pin, pin_state_t state);

/**
 * Write a 4-bit nibble to the data bus (D3–D6).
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
