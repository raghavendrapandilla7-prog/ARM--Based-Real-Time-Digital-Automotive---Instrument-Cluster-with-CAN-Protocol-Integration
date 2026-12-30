#include "check.h"
#include "node_a.h"

static CAN2 sent[8];
static int sent_count, tx_result;
static u32 adc_value[4];
static u32 now;
static volatile u32 dummy_reg;

volatile u32 *fake_reg(u32 addr) { (void)addr; return &dummy_reg; }
u32 millis(void) { return now; }
void vic_install(u32 s, u32 c, void (*isr)(void)) { (void)s; (void)c; (void)isr; }
u32 adc_read(u32 channel) { return adc_value[channel]; }

int can2_tx(CAN2 f)
{
    if (tx_result == 0) {
        sent[sent_count++] = f;
    }
    return tx_result;
}

static void step(void)
{
    sent_count = 0;
    node_a_step();
}

static void check_toggle(volatile u8 *request, u32 id, u32 on, u32 off)
{
    *request = 1;
    step();
    CHECK(sent_count == 1 && sent[0].id == id && sent[0].byteA == on && sent[0].dlc == 1);
    step();
    CHECK(sent_count == 0);
    *request = 1;
    step();
    CHECK(sent_count == 1 && sent[0].byteA == off);
}

int main(void)
{
    check_toggle(&flag1, 0x212, 2, 3);
    check_toggle(&flag3, 0x213, 4, 5);
    check_toggle(&flag2, 0x214, 6, 7);

    /* A rejected frame is retried with the same value. */
    tx_result = -1;
    flag1 = 1;
    step();
    CHECK(flag1 == 1);
    tx_result = 0;
    step();
    CHECK(sent_count == 1 && sent[0].byteA == HEADLIGHT_ON && flag1 == 0);

    adc_value[ADC_CH_SPEED] = 700;
    adc_value[ADC_CH_TEMP] = 1023;
    flag = 1;
    step();
    CHECK(sent_count == 2);
    CHECK(sent[0].id == 0x215 && sent[0].byteA == 700 && sent[0].dlc == 2);
    CHECK(sent[1].id == 0x216 && sent[1].byteA == 1023);

    adc_value[ADC_CH_SPEED] = ADC_ERROR;
    flag = 1;
    step();
    CHECK(sent_count == 1 && sent[0].id == 0x216);

    timer1_hook(99);
    CHECK(flag == 0);
    timer1_hook(100);
    CHECK(flag == 1);

    /* Contact bounce produces one request, even when it lasts past 50 ms. */
    now = 1000; eint1_isr();
    CHECK(flag1 == 1);
    flag1 = 0;
    now = 1030; eint1_isr();
    now = 1060; eint1_isr();
    CHECK(flag1 == 0);
    now = 1200; eint1_isr();
    CHECK(flag1 == 1);
    return REPORT();
}
