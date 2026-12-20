#include "draw.h"
#include "../screen.h"
#include "../private.h"

void draw_image(int x, int y, const unsigned char* rgba, int w, int h) {
    if (!gfx_active() || !rgba || w <= 0 || h <= 0) return;

    /* Обрезка по экрану: не гоняем цикл по тому, что всё равно невидимо */
    int j0 = y < 0 ? -y : 0;
    int i0 = x < 0 ? -x : 0;
    int j1 = (y + h > VIDEO_GFX_HEIGHT) ? VIDEO_GFX_HEIGHT - y : h;
    int i1 = (x + w > VIDEO_GFX_WIDTH)  ? VIDEO_GFX_WIDTH  - x : w;

    for (int j = j0; j < j1; j++) {
        for (int i = i0; i < i1; i++) {
            const unsigned char* p = rgba + ((j * w) + i) * 4;
            unsigned char a = p[3];
            if (a == 0) continue;

            rgba_t c = { p[0], p[1], p[2], a };
            draw_set_pixel(x + i, y + j, c);
        }
    }
}
