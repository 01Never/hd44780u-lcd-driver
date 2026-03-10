#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

#include "gpio.h"

typedef struct {
    volatile uint8_t *port;
    volatile uint8_t *ddr;
    uint8_t bit_num;
} gpio_pin_t;

static gpio_pin_t pin_map[GPIO_PIN_COUNT];

void gpio_setup(const lcd_cfg_t *cfg)
{
    const gpio_pin_cfg_t *pins[GPIO_PIN_COUNT] = {
        [LCD_PIN_RS] = &cfg->rs,
        [LCD_PIN_E ] = &cfg->e,
        [LCD_PIN_D3] = &cfg->d3,
        [LCD_PIN_D4] = &cfg->d4,
        [LCD_PIN_D5] = &cfg->d5,
        [LCD_PIN_D6] = &cfg->d6,
    };

    for (uint8_t i = 0; i < GPIO_PIN_COUNT; i++) {
        pin_map[i].port    = pins[i]->port;
        pin_map[i].ddr     = pins[i]->port - 1;  /* DDR is always PORT - 1 on AVR */
        pin_map[i].bit_num = pins[i]->bit;
        *pin_map[i].ddr   |= (1 << pin_map[i].bit_num);
    }
}

void gpio_set_pin(uint8_t pin, pin_state_t state)
{
    *pin_map[pin].port &= ~(1 << pin_map[pin].bit_num);
    *pin_map[pin].port |=  (state << pin_map[pin].bit_num);
}

void gpio_set_bus(uint8_t nibble)
{
    gpio_set_pin(LCD_PIN_D3, ((nibble >> 0) & 1));
    gpio_set_pin(LCD_PIN_D4, ((nibble >> 1) & 1));
    gpio_set_pin(LCD_PIN_D5, ((nibble >> 2) & 1));
    gpio_set_pin(LCD_PIN_D6, ((nibble >> 3) & 1));
}

void delay_us(uint32_t us)
{
    while (us--) _delay_us(1);
}

void delay_ms(uint32_t ms)
{
    while (ms--) _delay_ms(1);
}
