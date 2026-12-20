#include <stddef.h>

extern "C" {
#include "../../memory/memory.h"
}

// Минимальный C++-рантайм для freestanding-ядра (без исключений и RTTI).

void* operator new(size_t size) { return mem_alloc((int)size); }
void* operator new[](size_t size) { return mem_alloc((int)size); }
void operator delete(void* ptr) noexcept { mem_free(ptr); }
void operator delete[](void* ptr) noexcept { mem_free(ptr); }
void operator delete(void* ptr, size_t) noexcept { mem_free(ptr); }
void operator delete[](void* ptr, size_t) noexcept { mem_free(ptr); }

extern "C" {
    // Вызов чисто виртуального метода — остановка.
    void __cxa_pure_virtual() {
        for (;;) __asm__ volatile ("cli; hlt");
    }

    // Деструкторы глобальных объектов ядро не вызывает (ядро не завершается).
    int __cxa_atexit(void (*)(void*), void*, void*) { return 0; }
    void* __dso_handle = 0;
}
