//
// Created by yt6441 on 15.12.2026.
//

#include "u64.h"

u64_parts u64_from_u64(uint64_t v) {
    u64_parts r;
    r.lo = (uint32_t)v;
    r.hi = (uint32_t)(v >> 32);
    return r;
}

uint64_t u64_to_u64(u64_parts a) {
    return ((uint64_t)a.hi << 32) | a.lo;
}

u64_parts u64_add(u64_parts a, u64_parts b) {
    u64_parts r;
    r.lo = a.lo + b.lo;
    r.hi = a.hi + b.hi + (r.lo < a.lo ? 1u : 0u);
    return r;
}

u64_parts u64_sub(u64_parts a, u64_parts b) {
    u64_parts r;
    r.lo = a.lo - b.lo;
    r.hi = a.hi - b.hi - (a.lo < b.lo ? 1u : 0u);
    return r;
}

int u64_cmp(u64_parts a, u64_parts b) {
    if (a.hi != b.hi) return a.hi < b.hi ? -1 : 1;
    if (a.lo != b.lo) return a.lo < b.lo ? -1 : 1;
    return 0;
}

u64_parts u64_shr1(u64_parts a) {
    u64_parts r;
    r.lo = (a.lo >> 1) | (a.hi << 31);
    r.hi = a.hi >> 1;
    return r;
}

u64_parts u64_mul32(uint32_t a, uint32_t b) {
    u64_parts r;
    uint64_t p = (uint64_t)a * b;
    r.lo = (uint32_t)p;
    r.hi = (uint32_t)(p >> 32);
    return r;
}

/* Деление 64-битного на 32-битное, побитово (без __udivdi3) */
u64_parts u64_div32(u64_parts a, uint32_t d) {
    u64_parts q;
    if (d == 0) { q.lo = 0; q.hi = 0; return q; }

    q.hi = a.hi / d;
    uint32_t rem = a.hi % d;
    uint32_t qlo = 0;

    for (int i = 31; i >= 0; i--) {
        uint32_t bit = (a.lo >> i) & 1u;
        rem = (rem << 1) | bit;
        if (rem >= d) { rem -= d; qlo |= (1u << i); }
    }
    q.lo = qlo;
    return q;
}