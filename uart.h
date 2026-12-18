#ifndef UART_H
#define UART_H
void uart_putc(char c);
void uart_puts(const char *s);
void uart_put_dec(unsigned int n);
#endif
