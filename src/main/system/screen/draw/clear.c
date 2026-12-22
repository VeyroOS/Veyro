#include "internal.h"

/* Очистка всегда непрозрачная: альфа цвета не учитывается. */
void draw_clear(rgba_t c) {
    if (!gfx_active()) return;
    px_fill(gfx_fb(), px_pack(c), VIDEO_GFX_WIDTH * VIDEO_GFX_HEIGHT);
}
