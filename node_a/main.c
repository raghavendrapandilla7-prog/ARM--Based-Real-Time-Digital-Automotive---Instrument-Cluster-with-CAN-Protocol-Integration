#include "node_a.h"

int main(void)
{
    system_init();
    can2_init();
    adc_init();
    timer1_init();
    eint_init();
    irq_enable();

    while (1) {
        node_a_step();
    }
}
