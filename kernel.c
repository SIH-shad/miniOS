#define UART0_DR (*(volatile unsigned int *)0x101f1000)  /* data register */
#define UART0_FR (*(volatile unsigned int *)0x101f1018)  /* flag register */
#define UART_TXFF (1 << 5)                               /* transmit FIFO full */

static void uart_putc(char c)
{
    while (UART0_FR & UART_TXFF)
        ;                       /* wait until there is room */
    UART0_DR = c;
}

static void uart_puts(const char *s)
{
    while (*s) {
        if (*s == '\n')
            uart_putc('\r');    /* terminals need \r\n for a new line */
        uart_putc(*s++);
    }
}

void kmain(void)
{
    uart_puts("Hello from miniOS!\n");
    while (1)
        ;
}
