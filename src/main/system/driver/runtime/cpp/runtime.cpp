#include <stddef.h>

extern "C" {
#include "../../memory/memory.h"
}

void* operator new(size_t size) { return mem_alloc((int)size); }
void operator delete(void* ptr) { mem_free(ptr); }
void operator delete(void* ptr, size_t) { mem_free(ptr); }
