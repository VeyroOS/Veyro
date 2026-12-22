//
// Created by yt6441 on 15.12.2026.
//
#include "draw.h"
#include "../screen.h"
#include "../private.h"

int draw_width(void) {
    return gfx_active() ? VIDEO_GFX_WIDTH : 0;
}