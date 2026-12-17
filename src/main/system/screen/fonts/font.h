#ifndef OS_PIVAYE_FONT_H
#define OS_PIVAYE_FONT_H

#include <stdint.h>

typedef struct {
    uint32_t cp;
    const unsigned char* rgba;
    int w, h;
} glyph_t;

typedef struct {
    const char* name;
    const char* size;
    const glyph_t* glyphs;
    int count;
} font_desc_t;

void font_init(void);
void font_set(const char* name, const char* size);
const char* font_get_name(void);
const char* font_get_size(void);
const glyph_t* font_glyph(uint32_t cp);
uint32_t font_resolve_alias(const char* s, int* consumed);
void font_register(const char* font);

#define FONT_REGISTER(id_, name_, size_, glyphs_, count_) \
    static const font_desc_t __font_##id_ \
    __attribute__((section(".fonts"), used)) = { \
        name_, size_, glyphs_, count_ \
    }


/* Превращает путь "src/main/.../a.rgba" в имя символа
 * _binary_src_main_..._a_rgba_start */
#define FONT_IMAGE(path_) \
    ((const unsigned char*)& \
        _binary_##path_##_start)

#endif