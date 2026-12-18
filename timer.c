#include "timer.h"
#include "uart.h"

#define TIMER0_LOAD   (*(volatile unsigned int *)0x101E2000)
#define TIMER0_CTRL   (*(volatile unsigned int *)0x101E2008)
#define TIMER0_INTCLR (*(volatile unsigned int *)0x101E200C)
#define VIC_INTENABLE (*(volatile unsigned int *)0x10140010)

static volatile unsigned int ticks = 0;

void timer_init(unsigned int load)
{
    TIMER0_LOAD = load;
    /* enable | periodic | interrupt enable | 32-bit */
    TIMER0_CTRL = (1 << 7) | (1 << 6) | (1 << 5) | (1 << 1);
    VIC_INTENABLE = (1 << 4);          /* timer 0/1 is VIC source 4 */
}

void timer_handler(void)
{
    TIMER0_INTCLR = 1;                 /* acknowledge, or it fires forever */
    ticks++;
    uart_puts("tick ");
    uart_put_dec(ticks);
    uart_puts("\n");
}
