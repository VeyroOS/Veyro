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

    /* Конструкторы глобальных C++-объектов (вызываются из kernel_main) */
    .init_array ALIGN(4) :
    {
        __init_array_start = .;
        KEEP(*(SORT_BY_INIT_PRIORITY(.init_array.*) .init_array))
        __init_array_end = .;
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

    .auto_cmd : {
        __auto_cmd_start = .;
        KEEP(*(.auto_cmd))
        __auto_cmd_end = .;
    }

    /DISCARD/ :
    {
        *(.eh_frame*)
        *(.comment)
        *(.note*)
    }

}
