#include "font.h"
#include "../../../lang/lang.h"
#include "../../terminal/terminal.h"

extern const font_desc_t __fonts_start[];
extern const font_desc_t __fonts_end[];

static const font_desc_t* cur = 0;

void font_init(void) {
    cur = &__fonts_start[0];
}

void font_set(const char* name, const char* size) {
    for (const font_desc_t* f = __fonts_start; f < __fonts_end; f++) {
        if (str_equal(f->name, name) && str_equal(f->size, size)) {
            cur = f;
            return;
        }
    }
}

const char* font_get_name(void) { return cur ? cur->name : ""; }
const char* font_get_size(void) { return cur ? cur->size : ""; }

const uint8_t* font_glyph(uint32_t cp) {
    if (!cur) return 0;

    const font_desc_t* f = cur;

    if (cp < 0x80) {
        for (const font_desc_t* g = __fonts_start; g < __fonts_end; g++) {
            if (str_equal(g->name, "EN")) { f = g; break; }
        }
    } else if (cp >= 0x400 && cp < 0x450) {
        for (const font_desc_t* g = __fonts_start; g < __fonts_end; g++) {
            if (str_equal(g->name, "RU")) { f = g; break; }
        }
    }

    uint32_t idx = (f->base == 0) ? cp : cp - f->base;
    if (idx >= 128) return cur->data;
    return f->data + idx * f->h;
}

void font_register(const char* font) {
    print("\033[34m- \033[0m");
    print(font);
    print(" \x1B[37m[\x1B[32m OK \x1B[37m]\n");
}