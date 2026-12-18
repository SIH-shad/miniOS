#include "timer.h"

#define VIC_IRQSTATUS (*(volatile unsigned int *)0x10140000)

void irq_c_handler(void)
{
    if (VIC_IRQSTATUS & (1 << 4))
        timer_handler();
}
