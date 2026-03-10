#include "lcd.h"
#include "gpio.h"
#include <stdint.h>

/* HD44780 command codes — handy to have defined here */
#define LCD_CMD_CLEAR       0x01
#define LCD_CMD_HOME        0x02

/* Entry Mode Set (0x04) — OR in option bits */
#define LCD_CMD_ENTRY_MODE_BASE 0x04
#define LCD_CMD_ENTRY_MODE  0x06  /* default: increment, no shift (preserved) */
#define LCD_ENTRY_INCREMENT 0x02  /* cursor moves right */
#define LCD_ENTRY_DECREMENT 0x00  /* cursor moves left  */
#define LCD_ENTRY_SHIFT_ON  0x01  /* display shifts     */
#define LCD_ENTRY_SHIFT_OFF 0x00  /* display fixed      */

/* Display Control (0x08) — OR in option bits */
#define LCD_CMD_DISPLAY     0x08
#define LCD_DISPLAY_ON      0x04  /* display on         */
#define LCD_DISPLAY_OFF     0x00  /* display off        */
#define LCD_CURSOR_ON       0x02  /* cursor visible     */
#define LCD_CURSOR_OFF      0x00  /* cursor hidden      */
#define LCD_BLINK_ON        0x01  /* cursor blinks      */
#define LCD_BLINK_OFF       0x00  /* cursor steady      */

/* Convenience combo kept for compatibility */
#define LCD_CMD_DISPLAY_ON  0x0C  /* display on, cursor+blink off */

/* Cursor/Display Shift (0x10) — OR in option bits */
#define LCD_CMD_SHIFT           0x10
#define LCD_SHIFT_DISPLAY       0x08  /* shift display      */
#define LCD_SHIFT_CURSOR        0x00  /* shift cursor       */
#define LCD_SHIFT_RIGHT         0x04  /* shift right        */
#define LCD_SHIFT_LEFT          0x00  /* shift left         */

/* Function Set (0x20) — OR in option bits */
#define LCD_CMD_FUNCTION        0x20
#define LCD_FUNCTION_8BIT       0x10  /* 8-bit bus          */
#define LCD_FUNCTION_4BIT       0x00  /* 4-bit bus          */
#define LCD_FUNCTION_2LINE      0x08  /* 2-line display     */
#define LCD_FUNCTION_1LINE      0x00  /* 1-line display     */
#define LCD_FUNCTION_5X10       0x04  /* 5×10 font          */
#define LCD_FUNCTION_5X8        0x00  /* 5×8 font           */

/* Convenience combo kept for compatibility */
#define LCD_CMD_FUNCTION_4B 0x28  /* 4-bit, 2 lines, 5x8 font */

/* 4-bit initialisation reset value (sent as high nibble, 3× per datasheet) */
#define LCD_INIT_RESET_8BIT 0x30  /* 00110000 — Function Set DL=1, used only during init */

/* Set CGRAM address (0x40) — lower 6 bits = address */
#define LCD_CMD_SET_CGRAM   0x40

/* Set DDRAM address (0x80) — lower 7 bits = address */
#define LCD_CMD_SET_DDRAM   0x80

/* DDRAM row offsets for a 16×2 display */
#define LCD_ROW0_OFFSET     0x00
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
    gpio_set_pin(LCD_PIN_E, PIN_HIGH);
    delay_us(1);
    gpio_set_pin(LCD_PIN_E, PIN_LOW);
    delay_us(150);
}

/**
 * Send a single nibble with RS=0 and one E pulse.
 * Used only during the power-on reset sequence, before
 * 4-bit mode is established.
 */
static void lcd_bus_send_nibble(uint8_t nibble)
{
    gpio_set_pin(LCD_PIN_RS, PIN_LOW);
    gpio_set_bus(nibble);
    lcd_bus_pulse_enable();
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
    gpio_set_pin(LCD_PIN_RS, PIN_LOW);
    lcd_bus_send_byte(cmd);
}

/**
 * Send a data byte (RS = 1).
 */
static void lcd_bus_send_data(uint8_t data)
{
    /* TODO: set RS high, then send byte */
    gpio_set_pin(LCD_PIN_RS, PIN_HIGH);
    lcd_bus_send_byte(data);
}

/* ──────────────────────────────────────────────
 *  Layer 3: Public API
 * ────────────────────────────────────────────── */

void lcd_init(void)
{
    /* Wait for VCC to stabilise (datasheet: ≥ 15 ms) */
    delay_ms(15);

    /* Reset sequence — three high-nibble-only writes (DL=1).
     * Controller is in undefined state; these force it to 8-bit mode.
     * Each is one E pulse only — no low nibble follows. */
    lcd_bus_send_nibble(LCD_INIT_RESET_8BIT >> 4);
    delay_ms(5);           /* ≥ 4.1 ms */
    lcd_bus_send_nibble(LCD_INIT_RESET_8BIT >> 4);
    delay_us(150);         /* ≥ 100 µs */
    lcd_bus_send_nibble(LCD_INIT_RESET_8BIT >> 4);

    /* Switch to 4-bit mode — single high-nibble write (DL=0) */
    lcd_bus_send_nibble(LCD_CMD_FUNCTION >> 4);

    /* 4-bit mode active — all commands below are two-nibble transfers */

    /* Function Set: 4-bit bus, 2 lines, 5×8 font */
    lcd_bus_send_command(LCD_CMD_FUNCTION_4B);

    /* Display OFF */
    lcd_bus_send_command(LCD_CMD_DISPLAY);

    /* Clear Display (≥ 1.52 ms execution time) */
    lcd_bus_send_command(LCD_CMD_CLEAR);
    delay_ms(2);

    /* Entry Mode Set: cursor increments, display does not shift */
    lcd_bus_send_command(LCD_CMD_ENTRY_MODE);

    /* Display ON, cursor off, blink off — init complete */
    lcd_bus_send_command(LCD_CMD_DISPLAY_ON);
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
    lcd_bus_send_data(c);
}

void lcd_print(const char *str)
{
    uint8_t i = 0;
    while(str[i])
    {
        lcd_write_char(str[i]);
        i++;
    }
}