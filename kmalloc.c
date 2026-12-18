#include "kmalloc.h"
#include "uart.h"

#define RAM_END     0x02000000u      /* 32 MB, must match qemu -m 32M */
#define BLOCK_MAGIC 0xB10C0DEDu
#define ALIGN8(x)   (((x) + 7u) & ~7u)

typedef struct block {
    unsigned int  size;      /* payload bytes */
    unsigned int  free;      /* 1 = free, 0 = in use */
    struct block *next;
    unsigned int  magic;     /* detects bad pointers / corruption */
} block_t;                   /* 16 bytes, keeps payload 8-byte aligned */

extern char heap_start;      /* defined in linker.ld */
static block_t *head;

void kmem_init(void)
{
    head = (block_t *)&heap_start;
    head->size  = RAM_END - (unsigned int)&heap_start - sizeof(block_t);
    head->free  = 1;
    head->next  = 0;
    head->magic = BLOCK_MAGIC;
}

void *kmalloc(unsigned int n)
{
    if (n == 0) return 0;
    n = ALIGN8(n);

    for (block_t *b = head; b; b = b->next) {
        if (!b->free || b->size < n)
            continue;

        /* split if the leftover can hold a header plus at least 8 bytes */
        if (b->size >= n + sizeof(block_t) + 8) {
            block_t *rest = (block_t *)((char *)(b + 1) + n);
            rest->size  = b->size - n - sizeof(block_t);
            rest->free  = 1;
            rest->next  = b->next;
            rest->magic = BLOCK_MAGIC;
            b->size = n;
            b->next = rest;
        }
        b->free = 0;
        return b + 1;
    }
    return 0;                /* out of memory */
}

void kfree(void *p)
{
    if (!p) return;
    block_t *b = (block_t *)p - 1;
    if (b->magic != BLOCK_MAGIC) {
        uart_puts("kfree: bad pointer!\n");
        return;
    }
    b->free = 1;

    /* coalesce: merge every pair of adjacent free blocks */
    for (block_t *c = head; c && c->next; ) {
        if (c->free && c->next->free) {
            c->size += sizeof(block_t) + c->next->size;
            c->next  = c->next->next;
        } else {
            c = c->next;
        }
    }
}

unsigned int kmem_free_bytes(void)
{
    unsigned int total = 0;
    for (block_t *b = head; b; b = b->next)
        if (b->free) total += b->size;
    return total;
}

void kmem_dump(void)
{
    uart_puts("--- heap ---\n");
    for (block_t *b = head; b; b = b->next) {
        uart_puts(b->free ? "FREE " : "USED ");
        uart_put_hex((unsigned int)(b + 1));
        uart_puts("  size ");
        uart_put_dec(b->size);
        uart_puts("\n");
    }
}
