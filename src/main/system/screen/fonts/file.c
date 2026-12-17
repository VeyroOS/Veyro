//
// Created by yt6441 on 17.12.2026.
//

/* font_image.c */
#include <stdint.h>
#include "font.h"

typedef struct {
    const char* path;
    const unsigned char* data;
} image_entry_t;

extern const unsigned char _binary_src_main_system_screen_fonts_font_en_8x8_a_rgba_start[];
/* ... для каждого .rgba */

static const image_entry_t images[] = {
    { "src/main/system/screen/fonts/font/en/8x8/a.rgba",
      _binary_src_main_system_screen_fonts_font_en_8x8_a_rgba_start },
    /* ... */
};

const unsigned char* font_image(const char* path) {
    for (int i = 0; i < (int)(sizeof(images)/sizeof(images[0])); i++) {
        if (str_equal(images[i].path, path)) return images[i].data;
    }
    return 0;
}