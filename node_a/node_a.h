#ifndef NODE_A_H
#define NODE_A_H

#include "header.h"

#define SAMPLE_PERIOD_MS 100u
#define DEBOUNCE_MS      50u

/* Set by interrupts, cleared by node_a_step(). */
extern volatile u8 flag;  /* sample period elapsed */
extern volatile u8 flag1; /* headlight switch */
extern volatile u8 flag2; /* right indicator switch */
extern volatile u8 flag3; /* left indicator switch */

void eint_init(void);
void eint0_isr(void);
void eint1_isr(void);
void eint2_isr(void);
void node_a_step(void);

#endif
