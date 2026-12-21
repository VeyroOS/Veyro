# boot.s
---
Точка входа ядра и Multiboot-заголовок для загрузки через GRUB.

## Назначение

Файл отвечает за:
- размещение заголовка Multiboot в начале образа;
- передачу управления в `kernel_main`;
- настройку стека ядра;
- передачу адреса Multiboot-структуры из `ebx` первым аргументом `kernel_main`;
- остановку процессора, если `kernel_main` вернёт управление.

## Секции

### `.multiboot`

Содержит Multiboot-заголовок. GRUB ищет его в первых 8 КБ файла.

```asm
.long MB_MAGIC            # 0x1BADB002
.long MB_FLAGS            # 0
.long -(MB_MAGIC + MB_FLAGS)
```

· MB_MAGIC — магическое число Multiboot.
· MB_FLAGS = 0 — видеорежим у GRUB не запрашивается; ядро само включает графику через BGA/VBE.
· Контрольная сумма должна давать 0 при сложении трёх полей.

.text

Код точки входа _start:

```asm
mov $stack_top, %esp
push %ebx
call kernel_main
```

· esp устанавливается на вершину стека.
· ebx содержит указатель на Multiboot-структуру, переданный загрузчиком.
· push %ebx передаёт её как первый аргумент kernel_main(uint32_t multiboot_addr).
· call kernel_main передаёт управление C-коду.

Если kernel_main вернёт управление:

```asm
1:
    cli
    hlt
    jmp 1b
```

· cli запрещает прерывания.
· hlt останавливает процессор.
· jmp 1b не даёт выполнению уйти дальше.

.bss

Стек ядра:

```asm
stack_bottom:
.skip 65536
stack_top:
```

Размер стека — 64 КБ. Стек выровнен по 16 байт.

Связь с другими файлами

· kernel.c — вызывает kernel_main(uint32_t multiboot_addr).
· linker.ld — сохраняет секцию .multiboot через KEEP(*(.multiboot)).
· INT.c / screen — использует multiboot_addr для инициализации видео.

Примечания

· Заголовок должен находиться в первых 8 КБ бинарника.
· MB_FLAGS = 0 выбран намеренно: графика включается из ядра, а не через GRUB.
· При изменении сигнатуры kernel_main нужно синхронизировать push %ebx.
