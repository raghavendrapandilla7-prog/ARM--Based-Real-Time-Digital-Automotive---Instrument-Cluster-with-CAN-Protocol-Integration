/* Runs the CAN and ADC drivers against simulated registers. */
#include "check.h"
#include "header.h"

static struct {
    u32 addr;
    volatile u32 value;
} regs[64];
static u32 now;

volatile u32 *fake_reg(u32 addr)
{
    int i = 0;
    while (regs[i].addr && regs[i].addr != addr) {
        i++;
    }
    regs[i].addr = addr;
    return &regs[i].value;
}

u32 millis(void) { return now++; }
void vic_install(u32 s, u32 c, void (*isr)(void)) { (void)s; (void)c; (void)isr; }

int main(void)
{
    CAN2 f = {0x215, 0x3FF, 0, 0, 2};
    CAN2 r;
    u32 i, brp, tseg1, tseg2;

    can2_init();
    CHECK(C2MOD == 0 && AFMR == 2);
    CHECK(((PINSEL1 >> 14) & 0xF) == 0x5);

    /* Decode the bit timing back to a bit rate. */
    brp = (C2BTR & 0x3FF) + 1;
    tseg1 = ((C2BTR >> 16) & 0xF) + 1;
    tseg2 = ((C2BTR >> 20) & 0x7) + 1;
    CHECK(15000000u / (brp * (1 + tseg1 + tseg2)) == 125000u);

    C2SR = 0;
    CHECK(can2_tx(f) == -1); /* no free buffer: times out */
    C2SR = 1u << 2;
    CHECK(can2_tx(f) == 0);
    CHECK(C2TID1 == 0x215 && C2TDA1 == 0x3FF && C2TFI1 == (2u << 16) && C2CMR == 0x21);

    C2GSR = 1u << 7;
    C2MOD = 1;
    CHECK(can2_tx(f) == -1 && C2MOD == 0);

    CHECK(can2_rx_pop(&r) == -1);
    C2SR = 1;
    C2RFS = 2u << 16;
    for (i = 0; i < 17; i++) {
        C2RID = 0x200 + i;
        C2RDA = i;
        can2_rx_isr();
    }
    CHECK(can2_rx_dropped() == 1);
    for (i = 0; i < 16; i++) {
        CHECK(can2_rx_pop(&r) == 0 && r.id == 0x200 + i && r.byteA == i && r.dlc == 2);
    }
    CHECK(can2_rx_pop(&r) == -1);

    adc_init();
    CHECK(((PINSEL1 >> 24) & 0xF) == 0x5 && ((PINSEL1 >> 14) & 0xF) == 0x5);
    ADDR = 0;
    CHECK(adc_read(1) == ADC_ERROR);
    ADDR = (1u << 31) | (777u << 6);
    CHECK(adc_read(2) == 777);
    return REPORT();
}
