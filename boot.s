.section .text
.global _start
.extern irq_c_handler

_start:
    msr cpsr_c, #0xD2          @ IRQ mode, interrupts masked
    ldr sp, =irq_stack_top
    msr cpsr_c, #0xD3          @ back to SVC mode, interrupts masked
    ldr sp, =stack_top

    ldr r0, =vectors           @ copy 16 words (vectors + addresses) to 0x0
    mov r1, #0
    ldmia r0!, {r2-r9}
    stmia r1!, {r2-r9}
    ldmia r0!, {r2-r9}
    stmia r1!, {r2-r9}

    bl  kmain
hang:
    b   hang

vectors:
    ldr pc, reset_addr
    ldr pc, undef_addr
    ldr pc, swi_addr
    ldr pc, prefetch_addr
    ldr pc, data_addr
    nop
    ldr pc, irq_addr
    ldr pc, fiq_addr
reset_addr:    .word _start
undef_addr:    .word hang
swi_addr:      .word hang
prefetch_addr: .word hang
data_addr:     .word hang
               .word hang
irq_addr:      .word irq_handler
fiq_addr:      .word hang

irq_handler:
    sub   lr, lr, #4               @ fix return address
    stmfd sp!, {r0-r3, r12, lr}    @ save registers on the IRQ stack
    bl    irq_c_handler
    ldmfd sp!, {r0-r3, r12, pc}^   @ restore and return from interrupt
