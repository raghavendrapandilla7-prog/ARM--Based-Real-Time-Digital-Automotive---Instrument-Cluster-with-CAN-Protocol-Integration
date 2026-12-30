#include "node_a.h"

static void debounce(u32 *last, volatile u8 *request)
{
    u32 now = millis();
    if (now - *last >= DEBOUNCE_MS) {
        *request = 1;
    }
    *last = now;
}

/* SW1, P0.14 */
void IRQ_HANDLER eint1_isr(void)
{
    static u32 last;
    EXTINT = 1u << 1;
    debounce(&last, &flag1);
    VICVectAddr = 0;
}

/* SW2, P0.15 */
void IRQ_HANDLER eint2_isr(void)
{
    static u32 last;
    EXTINT = 1u << 2;
    debounce(&last, &flag2);
    VICVectAddr = 0;
}

/* SW3, P0.16 */
void IRQ_HANDLER eint0_isr(void)
{
    static u32 last;
    EXTINT = 1u << 0;
    debounce(&last, &flag3);
    VICVectAddr = 0;
}

void eint_init(void)
{
    PINSEL0 = (PINSEL0 & ~(0xFu << 28)) | (0xAu << 28); /* P0.14 EINT1, P0.15 EINT2 */
    PINSEL1 = (PINSEL1 & ~0x3u) | 0x1u;                 /* P0.16 EINT0 */
    EXTMODE = 0x7u;  /* edge sensitive */
    EXTPOLAR = 0;    /* falling edge */
    EXTINT = 0x7u;
    vic_install(2, VIC_CH_EINT0, eint0_isr);
    vic_install(3, VIC_CH_EINT1, eint1_isr);
    vic_install(4, VIC_CH_EINT2, eint2_isr);
}
