#include "internal.h"

void draw_image(int x, int y, const unsigned char* rgba, int w, int h) {
    int i0, i1, j0, j1;
    if (!gfx_active() || !rgba) return;
    if (!px_clip(x, w, VIDEO_GFX_WIDTH, &i0, &i1)) return;
    if (!px_clip(y, h, VIDEO_GFX_HEIGHT, &j0, &j1)) return;

    for (int j = j0; j < j1; j++) {
        const unsigned char* s = rgba + (j * w + i0) * 4;
        volatile uint32_t* d = px_row(x + i0, y + j);
        for (int i = i0; i < i1; i++, s += 4, d++)
            px_blend(d, s[0], s[1], s[2], s[3]);
    }
}
