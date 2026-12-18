#include "uart.h"
#include "timer.h"

static void irq_enable(void)
{
    unsigned int cpsr;
    __asm__ volatile ("mrs %0, cpsr" : "=r"(cpsr));
    cpsr &= ~0x80;                         /* clear the I (IRQ mask) bit */
    __asm__ volatile ("msr cpsr_c, %0" :: "r"(cpsr));
}

void kmain(void)
{
    uart_puts("miniOS booting...\n");
    timer_init(1000000);                   /* about 1 second at 1 MHz */
    irq_enable();
    uart_puts("interrupts on, main loop running\n");
    while (1)
        ;
}
