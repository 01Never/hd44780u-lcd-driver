#include "lcd.h"
#include "gpio.h"

/* HD44780 command codes — handy to have defined here */
#define LCD_CMD_CLEAR       0x01
#define LCD_CMD_HOME        0x02
#define LCD_CMD_ENTRY_MODE  0x06
#define LCD_CMD_DISPLAY_ON  0x0C
#define LCD_CMD_FUNCTION_4B 0x28  /* 4-bit, 2 lines, 5x8 font */
#define LCD_CMD_SET_DDRAM   0x80

#define LCD_ROW1_OFFSET     0x40

/* ──────────────────────────────────────────────
 *  Layer 2: Bus Protocol (static — internal only)
 *  Knows about nibbles, the E strobe, and the RS pin.
 * ────────────────────────────────────────────── */

/**
 * Strobe the Enable pin: HIGH → short delay → LOW.
 * This makes the LCD latch whatever is on the data bus.
 */
static void lcd_bus_pulse_enable(void)
{
    gpio_set_pin(LCD_PIN_RS, PIN_LOW);
    gpio_set_pin(LCD_PIN_E, PIN_HIGH);
    delay_us(1);
    gpio_set_pin(LCD_PIN_E, PIN_LOW);
    delay_us(150);
}

/**
 * Send a full byte over the 4-bit bus.
 * Splits into high nibble and low nibble,
 * pulsing E after each.
 */
static void lcd_bus_send_byte(uint8_t byte)
{
    /* send high nibble, pulse */
    gpio_set_bus(byte >> 4);
    lcd_bus_pulse_enable();

    /* send low nibble, pulse */
    gpio_set_bus(byte & 0x0F);
    lcd_bus_pulse_enable();
}

/**
 * Send a command byte (RS = 0).
 */
static void lcd_bus_send_command(uint8_t cmd)
{
    /* TODO: set RS low, then send byte */
}

/**
 * Send a data byte (RS = 1).
 */
static void lcd_bus_send_data(uint8_t data)
{
    /* TODO: set RS high, then send byte */
}

/* ──────────────────────────────────────────────
 *  Layer 3: Public API
 * ────────────────────────────────────────────── */

void lcd_init(void)
{
    /*
     * TODO: HD44780 initialization sequence
     *
     * Hint: the datasheet specifies a specific sequence of
     * delays and nibble writes to reliably enter 4-bit mode.
     * You'll call lcd_bus_send_command() and delay_us() here.
     */
}

void lcd_clear(void)
{
    /* TODO */
}

void lcd_set_cursor(uint8_t row, uint8_t col)
{
    /* TODO: compute DDRAM address from row/col, send command */
}

void lcd_write_char(char c)
{
    /* TODO */
}

void lcd_print(const char *str)
{
    /* TODO: iterate through str, send each char */
}