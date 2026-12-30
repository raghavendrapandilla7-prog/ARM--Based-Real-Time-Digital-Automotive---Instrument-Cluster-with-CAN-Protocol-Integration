#include "node_a.h"

volatile u8 flag, flag1, flag2, flag3;

/* Toggle an output. If the bus rejects the frame, keep the request pending. */
static void send_toggle(volatile u8 *request, u8 *state, u32 id, u32 on, u32 off)
{
    CAN2 v1 = {0};

    if (!*request) {
        return;
    }
    *request = 0;
    v1.id = id;
    v1.dlc = 1;
    v1.byteA = *state ? off : on;
    if (can2_tx(v1) == 0) {
        *state ^= 1u;
    } else {
        *request = 1;
    }
}

static void send_adc(u32 id, u32 channel)
{
    CAN2 v2 = {0};
    u32 raw = adc_read(channel);

    if (raw == ADC_ERROR) {
        return; /* Node B shows the value as stale */
    }
    v2.id = id;
    v2.dlc = 2;
    v2.byteA = raw;
    (void)can2_tx(v2);
}

void node_a_step(void)
{
    static u8 f1, f2, f3;

    send_toggle(&flag3, &f1, ID_LEFT, LEFT_ON, LEFT_OFF);
    send_toggle(&flag2, &f2, ID_RIGHT, RIGHT_ON, RIGHT_OFF);
    send_toggle(&flag1, &f3, ID_HEADLIGHT, HEADLIGHT_ON, HEADLIGHT_OFF);

    if (flag) {
        flag = 0;
        send_adc(ID_SPEED, ADC_CH_SPEED);
        send_adc(ID_TEMP, ADC_CH_TEMP);
    }
}

void timer1_hook(u32 now)
{
    if (now % SAMPLE_PERIOD_MS == 0) {
        flag = 1;
    }
}
