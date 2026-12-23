#include "internal.h"

draw_target_t draw_target = { 0, 0, 0, VIDEO_GFX_WIDTH, VIDEO_GFX_HEIGHT };

/* Очистка всегда непрозрачная: альфа цвета не учитывается. */
void draw_clear(rgba_t c) {
    if (!gfx_active()) return;
    uint32_t n = (uint32_t)(draw_target.x1 - draw_target.x0);
    for (int y = draw_target.y0; y < draw_target.y1; y++)
        px_fill(px_row(draw_target.x0, y), px_pack(c), n);
}
