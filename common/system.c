#include "header.h"

static void pll_feed(void)
{
    PLLFEED = 0xAAu;
    PLLFEED = 0x55u;
}

static void IRQ_HANDLER spurious_isr(void)
{
    VICVectAddr = 0;
}

/* 12 MHz crystal -> 60 MHz CCLK, 15 MHz PCLK. */
void system_init(void)
{
    PLLCFG = 0x24u; /* M = 5, P = 2 */
    PLLCON = 1u;
    pll_feed();
    while (!(PLLSTAT & (1u << 10))) {
    }
    PLLCON = 3u;
    pll_feed();

    MAMCR = 0;
    MAMTIM = 3u;
    MAMCR = 2u;
    VPBDIV = 0; /* PCLK = CCLK / 4 */

    VICDefVectAddr = (u32)(uintptr_t)spurious_isr;
}

void irq_enable(void)
{
    u32 cpsr;
    __asm__ volatile("mrs %0, cpsr\n\t"
                     "bic %0, %0, #0x80\n\t"
                     "msr cpsr_c, %0"
                     : "=r"(cpsr) : : "memory");
}

void vic_install(u32 slot, u32 channel, void (*isr)(void))
{
    VICIntSelect &= ~(1u << channel);
    VICVectAddrN(slot) = (u32)(uintptr_t)isr;
    VICVectCntlN(slot) = 0x20u | channel;
    VICIntEnable = 1u << channel;
}
