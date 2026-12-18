#ifndef KMALLOC_H
#define KMALLOC_H
void         kmem_init(void);
void        *kmalloc(unsigned int n);
void         kfree(void *p);
unsigned int kmem_free_bytes(void);
void         kmem_dump(void);
#endif
