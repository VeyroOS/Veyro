#include "internal.h"

#include "../fonts/font.h"

/* Следующий символ UTF-8. Не читает дальше конца строки; мусор пропускает. */
static uint32_t utf8_next(const char** s) {
    const uint8_t* p = (const uint8_t*)*s;
    uint32_t cp = *p++;
    int more = 0;
    if      (cp >= 0xF0) { cp &= 0x07; more = 3; }
    else if (cp >= 0xE0) { cp &= 0x0F; more = 2; }
    else if (cp >= 0xC0) { cp &= 0x1F; more = 1; }
    while (more-- > 0 && (*p & 0xC0) == 0x80) cp = (cp << 6) | (*p++ & 0x3F);
    *s = (const char*)p;
    return cp;
}

/* Глиф в цвете color: каналы и альфа глифа умножаются на цвет. */
static void draw_glyph(int x, int y, const glyph_t* g, rgba_t color) {
    int i0, i1, j0, j1;
    if (!CLIP_X(x, g->w, &i0, &i1)) return;
    if (!CLIP_Y(y, g->h, &j0, &j1)) return;

    for (int j = j0; j < j1; j++) {
        const unsigned char* s = g->rgba + (j * g->w + i0) * 4;
        volatile uint32_t* d = px_row(x + i0, y + j);
        for (int i = i0; i < i1; i++, s += 4, d++) {
            if (!s[3]) continue;            /* прозрачные пиксели глифа пропускаем */
            uint32_t rgb = (px_div255(s[0] * color.r) << 16) |
                           (px_div255(s[1] * color.g) << 8)  |
                            px_div255(s[2] * color.b);
            px_blend(d, rgb, px_div255(s[3] * color.a));
        }
    }
}

void draw_print(int x, int y, const char* s, rgba_t color) {
    if (!gfx_active() || !s) return;
    int x0 = x;

    while (*s) {
        uint32_t cp = utf8_next(&s);

        if (cp == '\n') { x = x0; y += 16; continue; }
        if (cp == '\t') { x += 8 * 4; continue; }

        const glyph_t* g = font_glyph(cp);
        if (g) {
            draw_glyph(x, y, g, color);
            x += g->w;
        } else {
            x += 8;
        }
    }
}
