//
// Created by yt6441 on 15.12.2026.
//
#include "draw.h"
#include "../screen.h"
#include "../private.h"

void draw_fill_rect(int x, int y, int w, int h, rgba_t c) {
    if (!gfx_active() || w <= 0 || h <= 0) return;
    if (c.a == 0) return;

    uint32_t v = ((uint32_t)c.r << 16) | ((uint32_t)c.g << 8) | c.b;
    volatile uint32_t* fb = gfx_fb();

    /* если прямоугольник частично вне экрана — обрезаем */
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > VIDEO_GFX_WIDTH)  w = VIDEO_GFX_WIDTH  - x;
    if (y + h > VIDEO_GFX_HEIGHT) h = VIDEO_GFX_HEIGHT - y;
    if (w <= 0 || h <= 0) return;

    for (int j = 0; j < h; j++) {
        volatile uint32_t* row = fb + (y + j) * VIDEO_GFX_WIDTH + x;
        for (int i = 0; i < w; i++) row[i] = v;
    }
}