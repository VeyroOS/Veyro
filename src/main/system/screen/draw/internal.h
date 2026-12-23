#ifndef OS_DRAW_INTERNAL_H
#define OS_DRAW_INTERNAL_H
/* Общие утилиты рисования. Снаружи draw/ не подключать. */
#include <stdint.h>
#include "draw.h"
#include "../screen.h"
#include "../private.h"

/*
 * Куда сейчас рисуют draw_*: обычно прямо в кадр (экран целиком),
 * а во время comp_present() — в задний буфер, только внутри грязной области.
 * Клип [x0, x1) x [y0, y1) всегда лежит в пределах экрана.
 */
typedef struct {
    volatile uint32_t* buf;     /* 0 = framebuffer */
    int x0, y0, x1, y1;
} draw_target_t;

extern draw_target_t draw_target;

static inline uint32_t px_pack(rgba_t c) {
    return ((uint32_t)c.r << 16) | ((uint32_t)c.g << 8) | c.b;
}

/* Быстрое x / 255 с округлением, точно для 0..255*255 */
static inline uint32_t px_div255(uint32_t v) {
    v += 128;
    return (v + (v >> 8)) >> 8;
}

/*
 * Смешивание: R и B считаются одним умножением (две 16-битные дорожки),
 * G отдельно. Результат тот же, что и по px_div255 для каждого канала.
 * rb/g — цвет источника, уже умноженный на альфу; ia = 255 - альфа.
 */
static inline uint32_t px_mix(uint32_t d, uint32_t rb, uint32_t g, uint32_t ia) {
    rb += (d & 0x00FF00FFu) * ia + 0x00800080u;
    rb = ((rb + ((rb >> 8) & 0x00FF00FFu)) >> 8) & 0x00FF00FFu;
    g = px_div255(g + ((d >> 8) & 0xFF) * ia);
    return rb | (g << 8);
}

/* Залить прямоугольник (внутренняя функция, снаружи — draw_rect). */
void draw_fill_rect(int x, int y, int w, int h, rgba_t color);

/* Смешать цвет 0x00RRGGBB с альфой a с пикселем. a == 0 не трогает. */
static inline void px_blend(volatile uint32_t* p, uint32_t src, uint32_t a) {
    if (a == 255)    *p = src;
    else if (a != 0) *p = px_mix(*p, (src & 0x00FF00FFu) * a, ((src >> 8) & 0xFF) * a, 255 - a);
}

static inline volatile uint32_t* px_row(int x, int y) {
    volatile uint32_t* base = draw_target.buf ? draw_target.buf : gfx_fb();
    return base + y * VIDEO_GFX_WIDTH + x;
}

/* Залить n пикселей подряд одной инструкцией */
static inline void px_fill(volatile uint32_t* dst, uint32_t v, uint32_t n) {
    __asm__ volatile ("cld; rep stosl"
                      : "+D"(dst), "+c"(n)
                      : "a"(v)
                      : "memory", "cc");
}

/* Скопировать n пикселей подряд */
static inline void px_copy(volatile uint32_t* dst, const volatile uint32_t* src, uint32_t n) {
    __asm__ volatile ("cld; rep movsl"
                      : "+D"(dst), "+S"(src), "+c"(n)
                      :
                      : "memory", "cc");
}

/*
 * Обрезать отрезок [pos, pos+len) по [lo, hi). На выходе [*from, *to) —
 * видимая часть в координатах самого отрезка. 0 — не видно ничего.
 * Считает в 64 битах, поэтому не переполняется при любых pos.
 */
static inline int px_clip(int pos, int len, int lo, int hi, int* from, int* to) {
    int64_t a = (int64_t)lo - pos, b = (int64_t)hi - pos;
    if (a < 0) a = 0;
    if (b > len) b = len;
    if (a >= b) return 0;
    *from = (int)a;
    *to   = (int)b;
    return 1;
}

#define CLIP_X(pos, len, f, t) px_clip((pos), (len), draw_target.x0, draw_target.x1, (f), (t))
#define CLIP_Y(pos, len, f, t) px_clip((pos), (len), draw_target.y0, draw_target.y1, (f), (t))

#endif // OS_DRAW_INTERNAL_H
