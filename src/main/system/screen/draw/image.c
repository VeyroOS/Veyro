#include "draw.h"
#include "../screen.h"
#include "../private.h"

void draw_image(int x, int y, const unsigned char* rgba, int w, int h) {
    if (!gfx_active() || !rgba || w <= 0 || h <= 0) return;

    for (int j = 0; j < h; j++) {
        for (int i = 0; i < w; i++) {
            const unsigned char* p = rgba + (j * w + i) * 4;
            unsigned char a = p[3];
            if (a == 0) continue;

            rgba_t c = { p[0], p[1], p[2], a };
            draw_set_pixel(x + i, y + j, c);
        }
    }
}