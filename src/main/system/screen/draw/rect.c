#include "internal.h"

/* Полупрозрачный цвет (0 < a < 255) смешивается с тем, что уже на экране. */
void draw_fill_rect(int x, int y, int w, int h, rgba_t c) {
    int i0, i1, j0, j1;
    if (!gfx_active() || c.a == 0) return;
    if (!px_clip(x, w, VIDEO_GFX_WIDTH, &i0, &i1)) return;
    if (!px_clip(y, h, VIDEO_GFX_HEIGHT, &j0, &j1)) return;

    uint32_t v = px_pack(c);
    for (int j = j0; j < j1; j++) {
        volatile uint32_t* row = px_row(x + i0, y + j);
        if (c.a == 255) {
            px_fill(row, v, (uint32_t)(i1 - i0));
        } else {
            for (int i = 0; i < i1 - i0; i++) px_blend(row + i, c.r, c.g, c.b, c.a);
        }
    }
}
