/* Shared types, CAN message map and driver API for both nodes. */
#ifndef HEADER_H
#define HEADER_H

#include "lpc2129.h"

#ifdef HOST_TEST
#define IRQ_HANDLER
#else
#define IRQ_HANDLER __attribute__((interrupt("IRQ")))
#endif

typedef struct {
    u32 id;
    u32 byteA; /* data bytes 0-3, byte 0 in the low bits */
    u32 byteB; /* data bytes 4-7 */
    u8 rtr;
    u8 dlc;
} CAN2;

/* 11-bit CAN identifiers and command values from the original Node A. */
#define ID_HEADLIGHT 0x212u
#define ID_LEFT      0x213u
#define ID_RIGHT     0x214u
#define ID_SPEED     0x215u
#define ID_TEMP      0x216u

#define HEADLIGHT_ON  0x2u
#define HEADLIGHT_OFF 0x3u
#define LEFT_ON       0x4u
#define LEFT_OFF      0x5u
#define RIGHT_ON      0x6u
#define RIGHT_OFF     0x7u

#define ADC_CH_TEMP  1u
#define ADC_CH_SPEED 2u

/* system.c */
void system_init(void);
void irq_enable(void);
void vic_install(u32 slot, u32 channel, void (*isr)(void));

/* timer.c: 1 ms tick on Timer 1 */
void timer1_init(void);
u32 millis(void);
void delay_ms(u32 ms);
void timer1_hook(u32 now); /* called from the tick ISR; supplied by each node */

/* adc.c: returns 0-1023, or ADC_ERROR on timeout */
#define ADC_ERROR 0xFFFFFFFFu
void adc_init(void);
u32 adc_read(u32 channel);

/* can.c: functions return 0 on success and -1 on failure */
void can2_init(void);
int can2_tx(CAN2 frame);
void can2_rx_irq_init(void);
int can2_rx_pop(CAN2 *frame);
u32 can2_rx_dropped(void);
void can2_rx_isr(void);

#endif
