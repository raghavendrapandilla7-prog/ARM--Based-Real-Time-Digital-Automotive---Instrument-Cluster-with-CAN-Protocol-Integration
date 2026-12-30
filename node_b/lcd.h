#ifndef LCD_H
#define LCD_H

/* HD44780 16x2 in 4-bit write-only mode. Requires the 1 ms tick. */
void lcd_init(void);
void lcd_write_line(unsigned row, const char *text);

#endif
