#include "internal.h"

void draw_set_pixel(int x, int y, rgba_t c) {
    if (!gfx_active() || x < 0 || x >= VIDEO_GFX_WIDTH || y < 0 || y >= VIDEO_GFX_HEIGHT)
        return;
    px_blend(px_row(x, y), c.r, c.g, c.b, c.a);
}
