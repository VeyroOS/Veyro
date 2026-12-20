#ifndef OS_PIVAYE_U64_H
#define OS_PIVAYE_U64_H

#include <stdint.h>

typedef struct {
    uint32_t lo;
    uint32_t hi;
} u64_parts;

u64_parts u64_from_u64(uint64_t v);
uint64_t  u64_to_u64(u64_parts a);

u64_parts u64_add(u64_parts a, u64_parts b);
u64_parts u64_sub(u64_parts a, u64_parts b);
int       u64_cmp(u64_parts a, u64_parts b);
u64_parts u64_shr1(u64_parts a);
u64_parts u64_mul32(uint32_t a, uint32_t b);
u64_parts u64_div32(u64_parts a, uint32_t d);

#endif // OS_PIVAYE_U64_H