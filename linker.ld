ENTRY(_start)

SECTIONS
{
    . = 0x10000;                 /* QEMU loads the kernel here */

    .text   : { *(.text*) }
    .rodata : { *(.rodata*) }
    .data   : { *(.data*) }
    .bss    : { *(.bss*) *(COMMON) }

    . = ALIGN(8);
    . = . + 0x4000;              /* reserve 16 KB for the stack */
    stack_top = .;
}
