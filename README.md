# Veyro OS
---
Veyro — минимальная 32-битная операционная система с собственным ядром,
терминалом, графикой, драйверами, потоками и поддержкой C++ без рантайма.

## Сборка
---
```bash
./build.sh
```

Скрипт компилирует .c, .cpp и .s, линкует ядро, проверяет Multiboot
и собирает ISO.

Запуск

```bash
qemu-system-i386 -cdrom build/Veyro.iso -display gtk,zoom-to-fit=on -vga std -m 128M
```

-vga std нужен для графического режима (Bochs VBE).

## Управление
---
F1 — текстовый режим, F2 — графический, F12 — переключение.
В терминале доступны help, echo, clear, mode, time, sleep,
gfx-test, thread-test, bash-test, poweroff.

## Журнал разработки
---

**[Devlog](MD/devlog/devlog.md)**

## structure
---

**.**  
**├─ [src/](MD/structure/structure.md)** *- исходный код*  
**├─ MD** *- главный справочный центр*  
**├─ zig/** *- компилятор C/C++*  
**├─ [tool/](MD/tool.md)** *- утилиты*  
**├─ CMakeLists.txt** *- настройки редактора*  
**└─ build.sh** *- скрипт сборки*  