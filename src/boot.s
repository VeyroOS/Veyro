
.section .multiboot,"a",@progbits
.align 4

.set MB_MAGIC, 0x1BADB002
.set MB_FLAGS, 0x00000000      /* видеорежим у GRUB НЕ просим: грузимся в
                                  обычном тексте, графику включает ядро
                                  само (см. main/system/screen/bga.c) */

.long MB_MAGIC
.long MB_FLAGS
.long -(MB_MAGIC + MB_FLAGS)

.section .text
.global _start

_start:
    mov $stack_top, %esp
    push %ebx
    call kernel_main

1:
    cli
    hlt
    jmp 1b

.section .bss
.align 16

stack_bottom:
.skip 65536
stack_top:
