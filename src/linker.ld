ENTRY(_start)

SECTIONS
{
    . = 1M;

    /* Multiboot-заголовок ОБЯЗАН быть в первых 8 КБ файла */
    .multiboot :
    {
        KEEP(*(.multiboot))
    }

    .text ALIGN(4K) :
    {
        *(.text*)
    }

    .rodata ALIGN(4K) :
    {
        *(.rodata*)
    }

    .fonts ALIGN(4K) :
    {
        __fonts_start = .;
        KEEP(*(.fonts))
        __fonts_end = .;
    }

    .data ALIGN(4K) :
    {
        *(.data*)
    }

    .bss ALIGN(4K) :
    {
        *(COMMON)
        *(.bss*)
    }
}
