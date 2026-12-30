#include "header.h"

static volatile u32 ticks;

static void IRQ_HANDLER timer1_isr(void)
{
    u32 now = ticks + 1u;
    T1IR = 1u;
    ticks = now;
    timer1_hook(now);
    VICVectAddr = 0;
}

void timer1_init(void)
{
    T1TCR = 2u;
    T1PR = 15u - 1u; /* 15 MHz PCLK -> 1 us count */
    T1MR0 = 1000u - 1u;
    T1MCR = 3u; /* interrupt and reset on match */
    vic_install(0, VIC_CH_TIMER1, timer1_isr);
    T1TCR = 1u;
}

u32 millis(void)
{
    return ticks;
}

void delay_ms(u32 ms)
{
    u32 start = ticks;
    /* <= guarantees at least ms full milliseconds */
    while (ticks - start <= ms) {
    }
}
