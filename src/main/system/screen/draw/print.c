//
// Created by yt6441 on 15.12.2026.
//
#include "draw.h"
#include "../screen.h"
#include "../private.h"

void draw_print(int x, int y, const char* s, rgba_t color) {
    if (!gfx_active() || !s) return;
    int x0 = x;

    while (*s) {
        uint32_t cp;
        uint8_t b = (uint8_t)*s;
        if (b < 0x80) { cp = b; s++; }
        else if ((b & 0xE0) == 0xC0) { cp = ((uint32_t)(b & 0x1F) << 6) | ((uint8_t)s[1] & 0x3F); s += 2; }
        else if ((b & 0xF0) == 0xE0) { cp = ((uint32_t)(b & 0x0F) << 12) | ((uint32_t)((uint8_t)s[1] & 0x3F) << 6) | ((uint8_t)s[2] & 0x3F); s += 3; }
        else { s++; continue; }

        if (cp == '\n') { x = x0; y += 16; continue; }
        if (cp == '\t') { x += 8 * 4; continue; }

        const uint8_t* g = font_glyph(cp);
        for (int r = 0; r < 16; r++)
            for (int c = 0; c < 8; c++)
                if (g[r] & (0x80 >> c))
                    draw_set_pixel(x + c, y + r, color);
        x += 8;
    }
}