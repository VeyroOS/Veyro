#include "font.h"
#include "../../../lang/c/lang.h"
#include "../../terminal/terminal.h"

/* Секция .fonts — автоматический подхват шрифтов линкером */
extern const font_desc_t __fonts_start[];
extern const font_desc_t __fonts_end[];

static const font_desc_t* cur = 0;

void font_init(void) {
    /* Выбираем первый зарегистрированный шрифт (EN, если есть) */
    cur = (__fonts_end - __fonts_start > 0) ? &__fonts_start[0] : 0;

    /* При желании — выбрать EN по умолчанию */
    for (const font_desc_t* f = __fonts_start; f < __fonts_end; f++) {
        if (str_equal(f->name, "EN")) { cur = f; break; }
    }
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

/* Поиск глифа по codepoint: сначала в текущем шрифте, затем EN/RU */
const glyph_t* font_glyph(uint32_t cp) {
    if (!cur) return 0;

    /* ASCII — ищем в EN, кириллица — в RU, остальное — в текущем */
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

    for (int i = 0; i < f->count; i++) {
        if (f->glyphs[i].cp == cp)
            return &f->glyphs[i];
    }
    return 0;
}

/* Алиасы: &[e89 -> ` и т.п. */
typedef struct {
    const char* alias;
    uint32_t    cp;
} alias_t;

static const alias_t aliases[] = {
    { "&[e89", '`' },
};
#define ALIAS_COUNT (sizeof(aliases) / sizeof(aliases[0]))

uint32_t font_resolve_alias(const char* s, int* consumed) {
    for (int i = 0; i < ALIAS_COUNT; i++) {
        const char* a = aliases[i].alias;
        int j = 0;
        while (a[j] && s[j] == a[j]) j++;
        if (a[j] == '\0') {
            if (consumed) *consumed = j;
            return aliases[i].cp;
        }
    }
    if (consumed) *consumed = 1;
    return 0;
}

void font_register(const char* font) {
    print("\033[34m- \033[0m");
    print(font);
    print(" \x1B[37m[\x1B[32m OK \x1B[37m]\n");
}