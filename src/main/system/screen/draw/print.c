#include "draw.h"
#include "../screen.h"
#include "../private.h"
#include "../fonts/font.h"      /* ← новый API: font_glyph -> glyph_t* */

void draw_print(int x, int y, const char* s, rgba_t color) {
    if (!gfx_active() || !s) return;
    int x0 = x;

    while (*s) {
        uint32_t cp;
        uint8_t b = (uint8_t)*s;
        if (b < 0x80) { cp = b; s++; }
        else if ((b & 0xE0) == 0xC0) {
            cp = ((uint32_t)(b & 0x1F) << 6) | ((uint8_t)s[1] & 0x3F);
            s += 2;
        } else if ((b & 0xF0) == 0xE0) {
            cp = ((uint32_t)(b & 0x0F) << 12) |
                 ((uint32_t)((uint8_t)s[1] & 0x3F) << 6) |
                 ((uint8_t)s[2] & 0x3F);
            s += 3;
        } else { s++; continue; }

        if (cp == '\n') { x = x0; y += 16; continue; }
        if (cp == '\t') { x += 8 * 4; continue; }

        const glyph_t* g = font_glyph(cp);      /* glyph_t*, raw RGBA */
        if (g) {
            draw_image(x, y, g->rgba, g->w, g->h);
            x += g->w;
        } else {
            x += 8;
        }
    }
}