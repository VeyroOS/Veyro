//
// Created by yt6441 on 15.12.2026.
//
#include "draw.h"
#include "../screen.h"
#include "../private.h"

static uint32_t pack(rgba_t c) {
    return ((uint32_t)c.r << 16) | ((uint32_t)c.g << 8) | c.b;
}

void draw_set_pixel(int x, int y, rgba_t c) {
    if (!gfx_active() || x < 0 || x >= VIDEO_GFX_WIDTH || y < 0 || y >= VIDEO_GFX_HEIGHT)
        return;
    if (c.a == 0) return;

    volatile uint32_t* p = &gfx_fb()[y * VIDEO_GFX_WIDTH + x];
    if (c.a == 255) {
        *p = pack(c);
        return;
    }

    uint32_t d = *p, a = c.a, ia = 255 - c.a;
    uint32_t r = (c.r * a + ((d >> 16) & 0xFF) * ia) / 255;
    uint32_t g = (c.g * a + ((d >> 8) & 0xFF) * ia) / 255;
    uint32_t b = (c.b * a + (d & 0xFF) * ia) / 255;
    *p = (r << 16) | (g << 8) | b;
}