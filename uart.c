#include "uart.h"

#define UART0_DR  (*(volatile unsigned int *)0x101f1000)
#define UART0_FR  (*(volatile unsigned int *)0x101f1018)
#define UART_TXFF (1 << 5)

void uart_putc(char c)
{
    while (UART0_FR & UART_TXFF)
        ;
    UART0_DR = c;
}

void uart_puts(const char *s)
{
    while (*s) {
        if (*s == '\n')
            uart_putc('\r');
        uart_putc(*s++);
    }
}

void uart_put_dec(unsigned int n)
{
    char buf[10];
    int i = 0;
    if (n == 0) { uart_putc('0'); return; }
    while (n) { buf[i++] = '0' + (n % 10); n /= 10; }
    while (i--) uart_putc(buf[i]);
}
void uart_put_hex(unsigned int n)
{
    uart_puts("0x");
    for (int i = 28; i >= 0; i -= 4)
        uart_putc("0123456789abcdef"[(n >> i) & 0xF]);
}
