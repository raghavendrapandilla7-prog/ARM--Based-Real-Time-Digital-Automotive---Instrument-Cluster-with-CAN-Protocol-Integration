#include "header.h"

#define ADC_CONFIG ((3u << 8) | (1u << 21)) /* 3.75 MHz ADC clock, powered up */
#define ADC_START  (1u << 24)
#define ADC_DONE   (1u << 31)

void adc_init(void)
{
    /* P0.28 = AIN1, P0.29 = AIN2 */
    PINSEL1 = (PINSEL1 & ~(0xFu << 24)) | (0x5u << 24);
    ADCR = ADC_CONFIG;
}

u32 adc_read(u32 channel)
{
    u32 guard = 10000u;
    u32 value;

    ADCR = ADC_CONFIG | (1u << channel) | ADC_START;
    do {
        value = ADDR;
    } while (!(value & ADC_DONE) && --guard);
    ADCR = ADC_CONFIG;

    return (value & ADC_DONE) ? ((value >> 6) & 0x3FFu) : ADC_ERROR;
}
