#include "header.h"

/* 15 MHz / (8 * 15 tq) = 125 kbit/s, sample point 86.7 % */
#define CAN_BTR_125K  0x001B0007u
#define TX_TIMEOUT_MS 5u

#define SR_RBS  (1u << 0)
#define SR_DOS  (1u << 1)
#define SR_TBS1 (1u << 2)
#define GSR_BS  (1u << 7)

#define CMR_SEND_BUF1 0x21u
#define CMR_RELEASE   0x04u
#define CMR_CLEAR_DOS 0x08u

#define QUEUE_SIZE 16u /* power of two */

/* Keeps queue data accesses on the correct side of the index update. */
#define BARRIER() __asm__ volatile("" : : : "memory")

static CAN2 queue[QUEUE_SIZE];
static volatile u32 q_head; /* written only by the ISR */
static volatile u32 q_tail; /* written only by the main loop */
static volatile u32 dropped;

void can2_init(void)
{
    /* P0.23 = RD2, P0.24 = TD2 */
    PINSEL1 = (PINSEL1 & ~(0xFu << 14)) | (0x5u << 14);
    C2MOD = 1u;
    C2IER = 0;
    AFMR = 2u; /* bypass the acceptance filter; IDs are checked in software */
    C2BTR = CAN_BTR_125K;
    C2MOD = 0;
}

int can2_tx(CAN2 frame)
{
    u32 start = millis();

    if (C2GSR & GSR_BS) {
        C2MOD = 0; /* leave the reset mode entered on bus-off */
        return -1;
    }
    while (!(C2SR & SR_TBS1)) {
        if (millis() - start > TX_TIMEOUT_MS) {
            return -1;
        }
    }

    C2TFI1 = ((u32)(frame.dlc & 0xFu) << 16) | (frame.rtr ? (1u << 30) : 0u);
    C2TID1 = frame.id & 0x7FFu;
    C2TDA1 = frame.byteA;
    C2TDB1 = frame.byteB;
    C2CMR = CMR_SEND_BUF1;
    return 0;
}

void IRQ_HANDLER can2_rx_isr(void)
{
    (void)C2ICR;
    if (C2SR & SR_RBS) {
        u32 head = q_head;
        if (head - q_tail < QUEUE_SIZE) {
            CAN2 *slot = &queue[head % QUEUE_SIZE];
            u32 rfs = C2RFS;
            slot->dlc = (u8)((rfs >> 16) & 0xFu);
            slot->rtr = (u8)((rfs >> 30) & 1u);
            slot->id = C2RID;
            slot->byteA = C2RDA;
            slot->byteB = C2RDB;
            BARRIER();
            q_head = head + 1u;
        } else {
            dropped++;
        }
        C2CMR = CMR_RELEASE;
    }
    if (C2SR & SR_DOS) {
        dropped++;
        C2CMR = CMR_CLEAR_DOS;
    }
    VICVectAddr = 0;
}

void can2_rx_irq_init(void)
{
    vic_install(1, VIC_CH_CAN2_RX, can2_rx_isr);
    C2IER = 1u;
}

int can2_rx_pop(CAN2 *frame)
{
    u32 tail = q_tail;
    if (tail == q_head) {
        return -1;
    }
    BARRIER();
    *frame = queue[tail % QUEUE_SIZE];
    BARRIER();
    q_tail = tail + 1u;
    return 0;
}

u32 can2_rx_dropped(void)
{
    return dropped;
}
