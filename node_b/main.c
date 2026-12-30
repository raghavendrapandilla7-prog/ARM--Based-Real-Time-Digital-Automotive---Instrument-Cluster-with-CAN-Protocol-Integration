#include "cluster.h"
#include "lcd.h"

/* Active-high LEDs */
#define LED_HEADLIGHT (1u << 17)
#define LED_LEFT      (1u << 18)
#define LED_RIGHT     (1u << 19)
#define LED_ALL       (LED_HEADLIGHT | LED_LEFT | LED_RIGHT)

#define REFRESH_MS 100u

void timer1_hook(u32 now)
{
    (void)now;
}

static void drive_lamps(lamps_t lamps)
{
    u32 on = (lamps.headlight ? LED_HEADLIGHT : 0u) |
             (lamps.left ? LED_LEFT : 0u) |
             (lamps.right ? LED_RIGHT : 0u);
    IO0CLR = LED_ALL & ~on;
    IO0SET = on;
}

int main(void)
{
    static cluster_t cluster;
    char line1[LCD_COLS + 1u], line2[LCD_COLS + 1u];
    u32 last_refresh = 0;

    system_init();
    PINSEL1 &= ~(0x3Fu << 2); /* GPIO on P0.17-P0.19 */
    IO0CLR = LED_ALL;
    IO0DIR |= LED_ALL;
    timer1_init();
    irq_enable();
    lcd_init();
    can2_init();
    can2_rx_irq_init();

    while (1) {
        CAN2 frame;
        u32 now = millis();

        while (can2_rx_pop(&frame) == 0) {
            cluster_on_frame(&cluster, &frame, now);
        }
        drive_lamps(cluster_lamps(&cluster, now));
        if (now - last_refresh >= REFRESH_MS) {
            last_refresh = now;
            cluster_render(&cluster, now, line1, line2);
            lcd_write_line(0, line1);
            lcd_write_line(1, line2);
        }
    }
}
