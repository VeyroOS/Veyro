#ifndef OS_PIVAYE_FONT_H
#define OS_PIVAYE_FONT_H

#include <stdint.h>

typedef struct {
    const char* name;       /* "RU" */
    const char* size;       /* "8x16" */
    int w, h;
    const uint8_t* data;    /* [128][16] */
    uint32_t base;          /* 0x400 для RU */
} font_desc_t;

void font_init(void);
void font_set(const char* name, const char* size);
const char* font_get_name(void);
const char* font_get_size(void);
const uint8_t* font_glyph(uint32_t cp);



void font_register(const char* font);
/* Макрос для регистрации шрифта в секции .fonts */
#define FONT_REGISTER(id_, name_, size_, w_, h_, data_, base_) \
    static const font_desc_t __font_##id_ \
    __attribute__((section(".fonts"), used)) = { \
        name_, size_, w_, h_, data_, base_ \
    }


#endif // OS_PIVAYE_FONT_H