#ifndef LCD_H
#define LCD_H

#include <stdint.h>

/**
 * LCD Driver for HD44780 (16x2, 4-bit mode)
 *
 * Layer 3 (public API):  lcd_*          — call these from main
 * Layer 2 (internal):    lcd_bus_*      — protocol details, don't call directly
 */

/* ──────────────────────────────────────────────
 *  Layer 3: Public API
 *  Thinks in characters, strings, and cursor positions.
 * ────────────────────────────────────────────── */

/**
 * Run the LCD power-on initialization sequence.
 * Must be called before any other lcd_ function.
 */
void lcd_init(void);

/**
 * Clear the display and return cursor to home.
 */
void lcd_clear(void);

/**
 * Move the cursor to a given row (0–1) and column (0–15).
 */
void lcd_set_cursor(uint8_t row, uint8_t col);

/**
 * Write a single character at the current cursor position.
 */
void lcd_write_char(char c);

/**
 * Write a null-terminated string starting at the current cursor position.
 */
void lcd_print(const char *str);

#endif /* LCD_H */