//
// Created by yt6441 on 15.12.2026.
//
#include "draw.h"
#include "../screen.h"
#include "../private.h"

rgba_t draw_get_pixel(int x, int y) {
    rgba_t c = {0, 0, 0, 0};
    if (!gfx_active() || x < 0 || x >= VIDEO_GFX_WIDTH || y < 0 || y >= VIDEO_GFX_HEIGHT)
        return c;
    uint32_t v = gfx_fb()[y * VIDEO_GFX_WIDTH + x];
    c.r = (v >> 16) & 0xFF;
    c.g = (v >> 8) & 0xFF;
    c.b = v & 0xFF;
    c.a = 255;
    return c;
}