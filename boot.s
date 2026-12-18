.section .text
.global _start

_start:
    ldr sp, =stack_top     @ point the stack pointer at our stack
    bl  kmain              @ call the C function kmain()
hang:
    b   hang               @ if kmain ever returns, loop forever


