#include "header.h"
#include "lcd.h"

/* D4-D7 on P0.4-P0.7, RS on P0.10, E on P0.11, RW tied to ground */
#define LCD_DATA (0xFu << 4)
#define LCD_RS   (1u << 10)
#define LCD_EN   (1u << 11)

/* Timer 1 counts microseconds and wraps every 1000. */
static void delay_us(u32 us)
{
    u32 last = T1TC;
    u32 elapsed = 0;

    while (elapsed <= us) {
        u32 now = T1TC;
        elapsed += (now >= last) ? now - last : now + 1000u - last;
        last = now;
    }
}

static void write_nibble(u32 nibble)
{
    IO0CLR = LCD_DATA;
    IO0SET = (nibble & 0xFu) << 4;
    IO0SET = LCD_EN;
    delay_us(2);
    IO0CLR = LCD_EN;
    delay_us(50);
}

static void write_byte(u32 value, int is_data)
{
    if (is_data) {
        IO0SET = LCD_RS;
    } else {
        IO0CLR = LCD_RS;
    }
    write_nibble(value >> 4);
    write_nibble(value);
}

void lcd_init(void)
{
    PINSEL0 &= ~((0xFFu << 8) | (0xFu << 20)); /* GPIO on the LCD pins */
    IO0CLR = LCD_DATA | LCD_RS | LCD_EN;
    IO0DIR |= LCD_DATA | LCD_RS | LCD_EN;

    delay_ms(50);
    write_nibble(0x3);
    delay_ms(5);
    write_nibble(0x3);
    delay_ms(1);
    write_nibble(0x3);
    write_nibble(0x2);
    write_byte(0x28, 0); /* 4-bit, two lines */
    write_byte(0x0C, 0); /* display on, cursor off */
    write_byte(0x06, 0); /* increment address */
    write_byte(0x01, 0); /* clear */
    delay_ms(2);
}

void lcd_write_line(unsigned row, const char *text)
{
    write_byte(row ? 0xC0u : 0x80u, 0);
    while (*text) {
        write_byte((u8)*text++, 1);
    }
}
