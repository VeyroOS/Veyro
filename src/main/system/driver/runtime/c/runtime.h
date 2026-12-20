#ifndef OS_RUNTIME_H
#define OS_RUNTIME_H
#include <stddef.h>

/* Минимальный C-рантайм для freestanding-ядра (нужен компилятору). */
void* memset(void* dest, int value, size_t count);
void* memcpy(void* dest, const void* src, size_t count);
void* memmove(void* dest, const void* src, size_t count);
int   memcmp(const void* a, const void* b, size_t count);



#endif // OS_RUNTIME_H
