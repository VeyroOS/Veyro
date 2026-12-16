//
// Created by yt6441 on 15.12.2026.
//
#include "draw.h"
#include "../screen.h"
#include "../private.h"

void draw_clear(rgba_t c) {
    draw_fill_rect(0, 0, VIDEO_GFX_WIDTH, VIDEO_GFX_HEIGHT, c);
}