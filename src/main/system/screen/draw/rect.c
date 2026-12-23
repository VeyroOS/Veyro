#include "internal.h"

/* Полупрозрачный цвет (0 < a < 255) смешивается с тем, что уже на экране. */
void draw_fill_rect(int x, int y, int w, int h, rgba_t c) {
    int i0, i1, j0, j1;
    if (!gfx_active() || c.a == 0) return;
    if (!CLIP_X(x, w, &i0, &i1)) return;
    if (!CLIP_Y(y, h, &j0, &j1)) return;

    uint32_t v = px_pack(c);
    /* цвет * альфа считается один раз на весь прямоугольник */
    uint32_t rb = (v & 0x00FF00FFu) * c.a, g = (uint32_t)c.g * c.a, ia = 255 - c.a;

    for (int j = j0; j < j1; j++) {
        volatile uint32_t* row = px_row(x + i0, y + j);
        if (c.a == 255) {
            px_fill(row, v, (uint32_t)(i1 - i0));
        } else {
            for (int i = 0; i < i1 - i0; i++) row[i] = px_mix(row[i], rb, g, ia);
        }
    }
}
