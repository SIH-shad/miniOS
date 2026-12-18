#include "uart.h"
#include "kmalloc.h"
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

    kmem_init();
    uart_puts("free heap: ");
    uart_put_dec(kmem_free_bytes());
    uart_puts(" bytes\n");

    void *a = kmalloc(100);
    void *b = kmalloc(200);
    void *c = kmalloc(50);
    (void)c;
    uart_puts("after 3 allocs:\n");
    kmem_dump();

    kfree(b);
    uart_puts("after freeing b:\n");
    kmem_dump();

    kfree(a);
    uart_puts("after freeing a (a+b should merge):\n");
    kmem_dump();

    void *d = kmalloc(250);
    uart_puts("after allocating 250 into the merged hole:\n");
    kmem_dump();
    (void)d;

    /* timer stays off for now so the output stays readable */
    while (1)
        ;
}
