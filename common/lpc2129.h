#ifndef LPC2129_H
#define LPC2129_H

#include <stdint.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;

/* Host tests replace the memory-mapped registers with a lookup table. */
#ifdef HOST_TEST
volatile u32 *fake_reg(u32 addr);
#define REG32(addr) (*fake_reg(addr))
#else
#define REG32(addr) (*(volatile u32 *)(addr))
#endif

/* System control */
#define MAMCR    REG32(0xE01FC000u)
#define MAMTIM   REG32(0xE01FC004u)
#define PLLCON   REG32(0xE01FC080u)
#define PLLCFG   REG32(0xE01FC084u)
#define PLLSTAT  REG32(0xE01FC088u)
#define PLLFEED  REG32(0xE01FC08Cu)
#define VPBDIV   REG32(0xE01FC100u)
#define EXTINT   REG32(0xE01FC140u)
#define EXTMODE  REG32(0xE01FC148u)
#define EXTPOLAR REG32(0xE01FC14Cu)

/* Pins and GPIO port 0 */
#define PINSEL0  REG32(0xE002C000u)
#define PINSEL1  REG32(0xE002C004u)
#define IO0SET   REG32(0xE0028004u)
#define IO0DIR   REG32(0xE0028008u)
#define IO0CLR   REG32(0xE002800Cu)

/* Timer 1 */
#define T1IR     REG32(0xE0008000u)
#define T1TCR    REG32(0xE0008004u)
#define T1TC     REG32(0xE0008008u)
#define T1PR     REG32(0xE000800Cu)
#define T1MCR    REG32(0xE0008014u)
#define T1MR0    REG32(0xE0008018u)

/* ADC */
#define ADCR     REG32(0xE0034000u)
#define ADDR     REG32(0xE0034004u)

/* CAN controller 2 and the shared acceptance filter */
#define AFMR     REG32(0xE003C000u)
#define C2MOD    REG32(0xE0048000u)
#define C2CMR    REG32(0xE0048004u)
#define C2GSR    REG32(0xE0048008u)
#define C2ICR    REG32(0xE004800Cu)
#define C2IER    REG32(0xE0048010u)
#define C2BTR    REG32(0xE0048014u)
#define C2SR     REG32(0xE004801Cu)
#define C2RFS    REG32(0xE0048020u)
#define C2RID    REG32(0xE0048024u)
#define C2RDA    REG32(0xE0048028u)
#define C2RDB    REG32(0xE004802Cu)
#define C2TFI1   REG32(0xE0048030u)
#define C2TID1   REG32(0xE0048034u)
#define C2TDA1   REG32(0xE0048038u)
#define C2TDB1   REG32(0xE004803Cu)

/* Vectored interrupt controller */
#define VICIntSelect   REG32(0xFFFFF00Cu)
#define VICIntEnable   REG32(0xFFFFF010u)
#define VICVectAddr    REG32(0xFFFFF030u)
#define VICDefVectAddr REG32(0xFFFFF034u)
#define VICVectAddrN(slot) REG32(0xFFFFF100u + 4u * (slot))
#define VICVectCntlN(slot) REG32(0xFFFFF200u + 4u * (slot))

#define VIC_CH_TIMER1  5u
#define VIC_CH_EINT0   14u
#define VIC_CH_EINT1   15u
#define VIC_CH_EINT2   16u
#define VIC_CH_CAN2_RX 27u

#endif
