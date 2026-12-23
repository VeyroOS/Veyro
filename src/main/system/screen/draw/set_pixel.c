#include "internal.h"

void draw_set_pixel(int x, int y, rgba_t c) {
    if (!gfx_active() || x < draw_target.x0 || x >= draw_target.x1 ||
        y < draw_target.y0 || y >= draw_target.y1)
        return;
    px_blend(px_row(x, y), px_pack(c), c.a);
}
