#include "internal.h"

void draw_image(int x, int y, const unsigned char* rgba, int w, int h) {
    int i0, i1, j0, j1;
    if (!gfx_active() || !rgba) return;
    if (!CLIP_X(x, w, &i0, &i1)) return;
    if (!CLIP_Y(y, h, &j0, &j1)) return;

    for (int j = j0; j < j1; j++) {
        /* пиксель R,G,B,A читается одним словом: 0xAABBGGRR */
        const uint32_t* s = (const uint32_t*)(const void*)(rgba + (j * w + i0) * 4);
        volatile uint32_t* d = px_row(x + i0, y + j);
        for (int i = i0; i < i1; i++, s++, d++) {
            uint32_t p = *s;
            px_blend(d, __builtin_bswap32(p) >> 8, p >> 24);
        }
    }
}
