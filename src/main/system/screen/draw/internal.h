#ifndef OS_DRAW_INTERNAL_H
#define OS_DRAW_INTERNAL_H
/* Общие утилиты рисования. Снаружи draw/ не подключать. */
#include <stdint.h>
#include "draw.h"
#include "../screen.h"
#include "../private.h"

static inline uint32_t px_pack(rgba_t c) {
    return ((uint32_t)c.r << 16) | ((uint32_t)c.g << 8) | c.b;
}

/* Быстрое x / 255 с округлением, точно для 0..255*255 */
static inline uint32_t px_div255(uint32_t v) {
    v += 128;
    return (v + (v >> 8)) >> 8;
}

/* Смешать цвет (r,g,b,a) с пикселем кадра. a == 0 не трогает. */
static inline void px_blend(volatile uint32_t* p, uint32_t r, uint32_t g, uint32_t b, uint32_t a) {
    if (a == 0) return;
    if (a != 255) {
        uint32_t d = *p, ia = 255 - a;
        r = px_div255(r * a + ((d >> 16) & 0xFF) * ia);
        g = px_div255(g * a + ((d >> 8) & 0xFF) * ia);
        b = px_div255(b * a + (d & 0xFF) * ia);
    }
    *p = (r << 16) | (g << 8) | b;
}

static inline volatile uint32_t* px_row(int x, int y) {
    return gfx_fb() + y * VIDEO_GFX_WIDTH + x;
}

/* Залить n пикселей подряд одной инструкцией */
static inline void px_fill(volatile uint32_t* dst, uint32_t v, uint32_t n) {
    __asm__ volatile ("cld; rep stosl"
                      : "+D"(dst), "+c"(n)
                      : "a"(v)
                      : "memory", "cc");
}

/*
 * Обрезать отрезок [pos, pos+len) по [0, max). На выходе [*from, *to) —
 * видимая часть в координатах самого отрезка. 0 — не видно ничего.
 * Считает без переполнения при любых pos.
 */
static inline int px_clip(int pos, int len, int max, int* from, int* to) {
    if (len <= 0 || pos >= max || (pos < 0 && pos <= -len)) return 0;
    *from = pos < 0 ? -pos : 0;
    *to   = len > max - pos ? max - pos : len;
    return 1;
}

#endif // OS_DRAW_INTERNAL_H
